#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <qboxlayout.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qdialog.h>
#include <qevent.h>
#include <qlabel.h>
#include "CalendarData.h"
#include "mainwindow.h"
#include <QScrollBar>
#include "Event.h"
#include "ClickableLabel.h"

#include <QDialog>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QColorDialog>
#include <QMessageBox>
#include <QLabel>
#include <QTableWidgetItem>
#include <QDate>
#include <QInputDialog>
#include <QSpinBox>


secondwindow::secondwindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::secondwindow), calendarData()
{
    ui->setupUi(this);
    // default calendar usage
}


secondwindow::secondwindow(CalendarData* sharedData, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::secondwindow)
    , calendarData(sharedData)
{
    ui->setupUi(this);
    this->setWindowTitle("Calendar 365");

    updateWeekLabel();

    connect(ui->datePushButton, &QPushButton::clicked, this, [this]() {
        QDate selectedDate = QDate::fromString(QInputDialog::getText(this, "Enter Date", "Format: dd/MM/yyyy"), "dd/MM/yyyy");
        //if (!selectedDate.isValid()) {
            //QMessageBox::warning(this, "Invalid Date", "Please enter a valid date in format dd/MM/yyyy");
            //return;
        //}

        jumpToDate(selectedDate);
    });

    connect(ui->monthView, &QPushButton::clicked, this, [=]() {
        if (!mainWindow) {
            mainWindow = new MainWindow(sharedData);
        }

        // Match size and position to current window
        mainWindow->resize(this->size());
        mainWindow->move(this->pos());

        mainWindow->show();
        this->hide();  // Optional: hide main window
    });


    ui->timeTable->setColumnCount(365);
    ui->timeTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto& months = calendarData->getMonths();

    populateTimeTable(months);

    connect(ui->arrowButton1, &QPushButton::clicked, this, &secondwindow::scrollWeekBack);

    connect(ui->arrowButton2, &QPushButton::clicked, this, &secondwindow::scrollWeekForward);

    ui->addButton->setEnabled(false);

    connect(ui->timeTable, &QTableWidget::cellClicked, this, &secondwindow::updateButtonState);

    connect(ui->reset, &QPushButton::clicked, this, &secondwindow::resetWeekCalendar);

    ui->timeTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->timeTable->setSelectionBehavior(QAbstractItemView::SelectItems);

    connect(ui->saveButton, &QPushButton::clicked, this, [this]() {
        saveCalendar("calendar.json");
    });

    loadCalendar("calendar.json");

    connect(ui->addButton, &QPushButton::clicked, this, [this]() {
        QTableWidgetItem* currentItem = ui->timeTable->currentItem();
        if (!currentItem) return;

        int col = currentItem->column();
        int startRow = currentItem->row();

        if (col < 2 || col >= allDates.size() + 2) return;

        Date& selectedDate = *allDates[col - 2];

        QDialog* eventDialog = new QDialog(this);
        eventDialog->setWindowTitle("Create Event");
        eventDialog->resize(300, 200);
        QVBoxLayout* layout = new QVBoxLayout(eventDialog);

        QLineEdit* nameBox = new QLineEdit(eventDialog);
        nameBox->setPlaceholderText("Event name");

        QComboBox* endTimeCombo = new QComboBox(eventDialog);
        for (int i = startRow + 0.5 ; i < ui->timeTable->rowCount(); ++i) {
            int totalMinutes = i * 30;
            int hour = totalMinutes / 60;
            int minute = totalMinutes % 60;
            QString timeLabel = QString("%1:%2").arg(hour, 2, 10, QChar('0')).arg(minute, 2, 10, QChar('0'));
            endTimeCombo->addItem(timeLabel, i);
        }

        QPushButton* colorPickerButton = new QPushButton("Pick Color", eventDialog);
        QPushButton* confirmButton = new QPushButton("Confirm", eventDialog);

        QColor selectedColor = Qt::yellow;
        string selectedColorS = "yellow";

        // 🔹 Number of weeks spin box
        QSpinBox* weeksSpinBox = new QSpinBox(eventDialog);
        weeksSpinBox->setMinimum(1);
        weeksSpinBox->setMaximum(52);
        weeksSpinBox->setValue(1); // Default = just this week

        QLabel* repeatLabel = new QLabel("Repeat for (weeks):");

        // Create a horizontal layout for label + spin box
        QHBoxLayout* repeatRow = new QHBoxLayout();
        repeatRow->addWidget(repeatLabel);
        repeatRow->addWidget(weeksSpinBox);

        // Add widgets to main layout
        layout->addWidget(nameBox);
        layout->addWidget(new QLabel("End Time:"));
        layout->addWidget(endTimeCombo);
        layout->addLayout(repeatRow); // ✅ label + spin box side by side
        layout->addWidget(colorPickerButton);
        layout->addWidget(confirmButton);

        connect(colorPickerButton, &QPushButton::clicked, this, [=, &selectedColor]() {
            QColor color = QColorDialog::getColor(selectedColor, eventDialog, "Select Event Color");
            if (color.isValid()) {
                selectedColor = color;
            }
        });

        connect(confirmButton, &QPushButton::clicked, this, [=, &selectedColor, &selectedDate]() mutable {
            QString name = nameBox->text();
            if (name.isEmpty()) {
                QMessageBox::warning(this, "Input Error", "Please enter an event name.");
                return;
            }

            int endRow = endTimeCombo->currentData().toInt();
            if (endRow < startRow) {
                QMessageBox::warning(this, "Invalid End Time", "End time must be after start time.");
                return;
            }

            double startTime = startRow * 0.5;
            double endTime   = (endRow + 1) * 0.5;

            // 🔹 Find the index of the selected date in allDates
            int startIndex = -1;
            for (int i = 0; i < allDates.size(); ++i) {
                if (allDates[i] == &selectedDate) {
                    startIndex = i;
                    break;
                }
            }
            if (startIndex == -1) return; // safety

            int repeatWeeks = weeksSpinBox->value();

            // 🔹 Conflict check loop BEFORE adding any events
            for (int w = 0; w < repeatWeeks; ++w) {
                int newIndex = startIndex + (7 * w);
                if (newIndex >= allDates.size()) break;

                Date* repeatDate = allDates[newIndex];
                for (const auto& existingEvent : repeatDate->getEvents()) {
                    bool overlaps = !(endTime <= existingEvent.getStartTime() ||
                                      startTime >= existingEvent.getEndTime());
                    if (overlaps) {
                        QMessageBox::warning(this, "Time Conflict",
                                             QString("Conflict with another event on %1.\n"
                                                     "No events were added.")
                                                 .arg(QDate(repeatDate->getYear(),
                                                            repeatDate->getMonth(),
                                                            repeatDate->getDay())
                                                          .toString("dd MMM yyyy")));
                        return; // 🚫 abort everything
                    }
                }
            }

            // 🔹 If no conflicts, add events
            for (int w = 0; w < repeatWeeks; ++w) {
                int newIndex = startIndex + (7 * w);
                if (newIndex >= allDates.size()) break;

                Event newEvent(name.toStdString(), startTime, endTime, selectedColor);
                allDates[newIndex]->addEvent(newEvent);
            }

            // Refresh timetable
            auto& months = calendarData->getMonths();
            populateTimeTable(months);

            eventDialog->accept();
        });

        eventDialog->exec();
    });
}

secondwindow::~secondwindow()
{
    delete ui;
}

void secondwindow::saveCalendar(const QString& filename) {
    QJsonArray monthsArray;

    for (Month& month : calendarData->getMonths()) {
        QJsonArray datesArray;

        for (const Date& date : month.getDates()) {
            QJsonObject dateObj;
            dateObj["day"] = date.day;
            dateObj["month"] = date.month;
            dateObj["year"] = date.year;
            dateObj["dayType"] = QString::fromStdString(date.dayType);
            dateObj["note"] = QString::fromStdString(date.note);

            // 🔹 User Notes
            QJsonArray notesArray;
            for (int i = 0; i < date.notes.size(); ++i) {
                QJsonObject noteObj;
                noteObj["text"] = QString::fromStdString(date.notes[i]);
                noteObj["color"] = date.noteColors[i].name(); // Save as hex string
                notesArray.append(noteObj);
            }
            dateObj["notes"] = notesArray;

            // 🔹 Default Notes
            QJsonArray dNotesArray;
            for (int i = 0; i < date.dNotes.size(); ++i) {
                QJsonObject dNoteObj;
                dNoteObj["text"] = QString::fromStdString(date.dNotes[i]);
                dNoteObj["color"] = date.dNoteColors[i].name();
                dNotesArray.append(dNoteObj);
            }
            dateObj["defaultNotes"] = dNotesArray;

            // 🔹 Events
            QJsonArray eventsArray;
            for (const Event& ev : date.events) {
                QJsonObject evObj;
                evObj["name"] = QString::fromStdString(ev.getEventName());
                evObj["start"] = ev.getStartTime();
                evObj["end"] = ev.getEndTime();
                evObj["color"] = ev.getColor().name();
                eventsArray.append(evObj);
            }
            dateObj["events"] = eventsArray;

            datesArray.append(dateObj);
        }

        QJsonObject monthObj;
        monthObj["dates"] = datesArray;
        monthsArray.append(monthObj);
    }

    QJsonDocument doc(monthsArray);
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}

void secondwindow::loadCalendar(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return;

    QJsonArray monthsArray = doc.array();
    auto& months = calendarData->getMonths();

    for (int m = 0; m < monthsArray.size() && m < months.size(); ++m) {
        QJsonArray datesArray = monthsArray[m].toObject()["dates"].toArray();
        auto& month = months[m];

        for (int d = 0; d < datesArray.size() && d < month.getDates().size(); ++d) {
            QJsonObject dateObj = datesArray[d].toObject();
            Date& date = month.getDates()[d];

            date.day = dateObj["day"].toInt();
            date.month = dateObj["month"].toInt();
            date.year = dateObj["year"].toInt();
            date.dayType = dateObj["dayType"].toString().toStdString();
            date.note = dateObj["note"].toString().toStdString();

            // 🔹 User Notes
            date.notes.clear();
            date.noteColors.clear();
            QJsonArray notesArray = dateObj["notes"].toArray();
            for (auto n : notesArray) {
                QJsonObject noteObj = n.toObject();
                date.notes.push_back(noteObj["text"].toString().toStdString());
                date.noteColors.push_back(QColor(noteObj["color"].toString()));
            }

            // 🔹 Default Notes
            date.dNotes.clear();
            date.dNoteColors.clear();
            QJsonArray dNotesArray = dateObj["defaultNotes"].toArray();
            for (auto n : dNotesArray) {
                QJsonObject noteObj = n.toObject();
                date.dNotes.push_back(noteObj["text"].toString().toStdString());
                date.dNoteColors.push_back(QColor(noteObj["color"].toString()));
            }

            // 🔹 Events
            date.events.clear();
            QJsonArray eventsArray = dateObj["events"].toArray();
            for (auto e : eventsArray) {
                QJsonObject evObj = e.toObject();
                Event ev(
                    evObj["name"].toString().toStdString(),
                    evObj["start"].toDouble(),
                    evObj["end"].toDouble(),
                    QColor(evObj["color"].toString())
                    );
                date.events.push_back(ev);
            }
        }
    }
    // Refresh UI
    populateTimeTable(months);
}

void secondwindow::populateTimeTable(std::vector<Month>& months) {

    allDates = flattenDates(months);

    ui->timeTable->clearContents();

    std::map<int, int> maxNotesPerRow;

    // 🔧 Set up for 365 columns (1 per day)
    ui->timeTable->setColumnCount(371); // or 366 if it's a leap year
    // Row count assumed already set in Designer (48 rows for 30-min slots)

    ui->timeTable->setHorizontalHeaderItem(0, new QTableWidgetItem("Monday"));
    disableColumn(0);

    ui->timeTable->setHorizontalHeaderItem(1, new QTableWidgetItem("Tuesday"));
    disableColumn(1);

    ui->timeTable->setHorizontalHeaderItem(2, new QTableWidgetItem("Wednesday"));
    disableColumn(2);

    for (int row = 0; row < ui->timeTable->rowCount(); ++row) {
        QWidget* placeholder = new QWidget;
        QVBoxLayout* layout = new QVBoxLayout(placeholder);
        layout->setContentsMargins(2, 2, 2, 2);
        layout->setSpacing(2);

        QLabel* empty = new QLabel("");  // empty visual space
        layout->addWidget(empty);
        placeholder->setLayout(layout);

        ui->timeTable->setCellWidget(row, 0, placeholder);
        ui->timeTable->setCellWidget(row, 1, placeholder);
    }


    int col = 3; // column index across entire year
    int row = 0;

    for (Month& month : months) {
        for (Date& date : month.getDates()) {

            ui->timeTable->setHorizontalHeaderItem(col, new QTableWidgetItem(QString::fromStdString(date.getDayOfWeek() + "\n" + date.print())));

            QWidget* cellWidget = new QWidget;
            QVBoxLayout* layout = new QVBoxLayout(cellWidget);
            layout->setContentsMargins(2, 2, 2, 2);
            layout->setSpacing(2);

            for (int i = 0; i < date.getDNoteSize(); ++i) {
                const std::string& noteText = date.getDNote()[i];
                QColor color = "";  // default yellow

                if (i < date.getDNoteColor().size()) {
                    color = date.getDNoteColor()[i];
                }

                QLabel* noteLabel = new QLabel(QString::fromStdString(noteText));
                noteLabel->setStyleSheet("background-color: " + color.name() + ";");
                noteLabel->setAlignment(Qt::AlignCenter);
                noteLabel->setWordWrap(true);
                layout->addWidget(noteLabel);

            }

            for (int i = 0; i < date.getNoteSize(); ++i) {
                const std::string& noteText = date.getNote()[i];
                QColor color = "";  // default yellow

                if (i < date.getNoteColor().size()) {
                    color = date.getNoteColor()[i];
                }

                QLabel* noteLabel = new QLabel(QString::fromStdString(noteText));
                noteLabel->setStyleSheet("background-color: " + color.name() + ";");
                noteLabel->setAlignment(Qt::AlignCenter);
                noteLabel->setWordWrap(true);
                layout->addWidget(noteLabel);

            }

            cellWidget->setLayout(layout);

            QTableWidgetItem* item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

            for (int row = 0; row < ui->timeTable->rowCount(); ++row) {
                QTableWidgetItem* item = new QTableWidgetItem();
                item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
                ui->timeTable->setItem(row, col, item);

                if (row == 0) {
                    // Only the top row shows notes with layout
                    cellWidget->setLayout(layout);
                    ui->timeTable->setCellWidget(row, col, cellWidget);
                }
            }

            int notesCount = date.getNoteSize();
            if (maxNotesPerRow.find(row) == maxNotesPerRow.end() || maxNotesPerRow[row] < notesCount) {
                maxNotesPerRow[row] = notesCount;
            }

            for (const auto& pair : maxNotesPerRow) {
                int row = pair.first;
                int notesCount = pair.second;
                int newHeight = 60 + 20 * notesCount;
                ui->timeTable->setRowHeight(row, newHeight);
            }


            int dayIndex = col - 2;
            for (const Event& ev : date.getEvents()) {
                QString name = QString::fromStdString(ev.getEventName());
                QColor color = ev.getColor();
                double startTime = ev.getStartTime();
                double endTime = ev.getEndTime();

                int startRow = static_cast<int>(startTime / 0.5); // Assuming 30min slots
                int endRow = static_cast<int>((endTime / 0.5) - 1);
                int spanLength = endRow - startRow + 1;

                int requiredColumn = dayIndex + 2;

                // Create or get existing container
                QWidget* cellWidget = ui->timeTable->cellWidget(startRow, requiredColumn);
                QHBoxLayout* hLayout = nullptr;

                if (!cellWidget) {
                    cellWidget = new QWidget();
                    hLayout = new QHBoxLayout(cellWidget);
                    hLayout->setContentsMargins(0, 0, 0, 0);
                    hLayout->setSpacing(2);
                    cellWidget->setLayout(hLayout);

                    ui->timeTable->setCellWidget(startRow, requiredColumn, cellWidget);
                    ui->timeTable->setSpan(startRow, requiredColumn, spanLength, 1);
                } else {
                    hLayout = qobject_cast<QHBoxLayout*>(cellWidget->layout());
                }

                // Create the label
                ClickableLabel* eventLabel = new ClickableLabel();
                eventLabel->setText(name);
                eventLabel->setStyleSheet("background-color: " + color.name() +
                                          "; border-radius: 6px; color: black; padding: 4px;");
                eventLabel->setAlignment(Qt::AlignCenter);
                eventLabel->setWordWrap(true);

                eventLabel->setProperty("eventId", ev.getEventId());
                eventLabel->setProperty("dayIndex", dayIndex);
                eventLabel->setProperty("startRow", startRow);
                eventLabel->setProperty("column", requiredColumn);

                connect(eventLabel, &ClickableLabel::clicked, this, [=]() {
                    // If the previously selected label was destroyed by a refresh, drop it
                    if (selectedLabel && !selectedLabel->parent()) {
                        selectedLabel = nullptr;
                    }

                    // Remove border from previous (still-alive) selection
                    if (selectedLabel && selectedLabel != eventLabel) {
                        QString prev = selectedLabel->styleSheet();
                        prev.replace("border: 1px solid black;", "");
                        selectedLabel->setStyleSheet(prev);
                    }

                    // Select this one
                    selectedLabel    = eventLabel;
                    selectedEventId  = eventLabel->property("eventId").toString();
                    selectedDayIndex = dayIndex;

                    // Add border if not already present
                    QString cur = eventLabel->styleSheet();
                    if (!cur.contains("border: 1px solid black;")) {
                        eventLabel->setStyleSheet(cur + "border: 1px solid black;");
                    }
                });


                hLayout->addWidget(eventLabel);
            }
            ++col;
        }
    }

    ui->timeTable->setHorizontalHeaderItem(368, new QTableWidgetItem("Friday"));
    disableColumn(368);

    ui->timeTable->setHorizontalHeaderItem(369, new QTableWidgetItem("Saturday"));
    disableColumn(369);

    ui->timeTable->setHorizontalHeaderItem(370, new QTableWidgetItem("Sunday"));
    disableColumn(370);
}


void secondwindow::updateButtonState() {
    QTableWidgetItem* currentItem = ui->timeTable->currentItem();
    bool isEnabled = currentItem && currentItem->flags().testFlag(Qt::ItemIsEnabled);
    ui->addButton->setEnabled(isEnabled);
}

void secondwindow::updateWeekLabel() {
    if (allDates.empty() || currentWeekStartColumn < 0 || currentWeekStartColumn >= allDates.size())
        return;

    Date* rawDate = allDates[currentWeekStartColumn];
    QDate currentDate(rawDate->getYear(), rawDate->getMonth(), rawDate->getDay());

    // Align to Monday (1 = Monday, 7 = Sunday)
    int daysToSubtract = currentDate.dayOfWeek() - 2;
    QDate monday = currentDate.addDays(-daysToSubtract);

    QDate sunday = monday.addDays(6);  // End of the week

    QString startStr = monday.toString("d/M/yyyy");
    QString endStr = sunday.toString("d/M/yyyy");

    ui->datePushButton->setText(startStr + " - " + endStr);
}


void secondwindow::scrollWeekForward() {
    currentWeekStartColumn += 7;
    if (currentWeekStartColumn >= ui->timeTable->columnCount())
        currentWeekStartColumn = ui->timeTable->columnCount() - 1;

    ui->timeTable->horizontalScrollBar()->setValue(currentWeekStartColumn);
    updateWeekLabel();
}

void secondwindow::scrollWeekBack() {
    currentWeekStartColumn -= 7;
    if (currentWeekStartColumn < 0)
        currentWeekStartColumn = 0;

    ui->timeTable->horizontalScrollBar()->setValue(currentWeekStartColumn);
    updateWeekLabel();
}

std::vector<Date*> secondwindow::flattenDates(std::vector<Month>& months) {
    std::vector<Date*> allDates;
    for (Month& m : months) {
        for (Date& d : m.getDates()) {
            allDates.push_back(&d);
        }
    }
    return allDates;
}

void secondwindow::disableColumn(int colIndex) {
    int rowCount = ui->timeTable->rowCount();
    for (int row = 0; row < rowCount; ++row) {
        QTableWidgetItem* item = ui->timeTable->item(row, colIndex);
        if (!item) {
            item = new QTableWidgetItem("");
            ui->timeTable->setItem(row, colIndex, item);
        }
        item->setFlags(Qt::NoItemFlags); // disables editing, selection, focus
    }
}

void secondwindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Delete && selectedLabel) {
        if (selectedDayIndex >= 0 && selectedDayIndex < allDates.size()) {
            allDates[selectedDayIndex]->removeEventById(selectedEventId);
        }

        int row = selectedLabel->property("startRow").toInt();
        int col = selectedLabel->property("column").toInt();

        ui->timeTable->removeCellWidget(row, col);
        ui->timeTable->setSpan(row, col, 1, 1);

        selectedLabel = nullptr;
        selectedEventId.clear();
        selectedDayIndex = -1;
    }
}

void secondwindow::jumpToDate(const QDate& targetDate) {
    if (!targetDate.isValid() || allDates.empty()) return;

    // 1) Find target date index in allDates
    int targetIndex = -1;
    for (int i = 0; i < allDates.size(); ++i) {
        if (allDates[i]->getYear()  == targetDate.year() &&
            allDates[i]->getMonth() == targetDate.month() &&
            allDates[i]->getDay()   == targetDate.day()) {
            targetIndex = i;
            break;
        }
    }
    if (targetIndex == -1) return;

    // 2) Compute the first visible column of the target date's week
    QDate firstDate(allDates[0]->getYear(),
                    allDates[0]->getMonth(),
                    allDates[0]->getDay());
    int fillerOffset = firstDate.dayOfWeek() - 1; // number of filler columns before the first real date

    // Each scroll moves 7 columns; compute which "scroll index" includes the target
    int targetColumn = fillerOffset + targetIndex; // column where target lives in the table
    int currentScroll = currentWeekStartColumn;

    // Compute number of 7-column jumps needed
    int jumps = 0;
    if (targetColumn < currentScroll) {
        jumps = (currentScroll - targetColumn + 6) / 7; // round up
        for (int i = 0; i < jumps; ++i) scrollWeekBack();
    } else if (targetColumn >= currentScroll + 7) {
        jumps = (targetColumn - currentScroll) / 7; // integer division
        for (int i = 0; i < jumps; ++i) scrollWeekForward();
    }

    // Now the target date is visible in the current week
}


void secondwindow::resetWeekCalendar() {

    selectedLabel   = nullptr;
    selectedEventId.clear();
    selectedDayIndex = -1;
    // Loop through all months/dates and clear ONLY user-added notes
    for (Month& month : calendarData->getMonths()) {
        for (Date& day : month.getDates()) {

            day.clearUserEvents(); // We'll make this function

        }
    }

    for (int c = 0; c < ui->timeTable->columnCount(); ++c) {
        for (int r = 0; r < ui->timeTable->rowCount(); ++r) {
            ui->timeTable->setSpan(r, c, 1, 1); // remove all spans
        }
    }

    ui->timeTable->clearContents();
    ui->timeTable->setRowCount(49);          // reset back to default rows
    ui->timeTable->setColumnCount(371);      // reset back to default cols

    auto& months = calendarData->getMonths();
    populateTimeTable(months);

}





