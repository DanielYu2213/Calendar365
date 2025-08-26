#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "secondwindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QDialog>
#include <QTextEdit>
#include <QColor>
#include <QColorDialog>
#include <QButtonGroup>
#include <QDebug>
#include <QString>
#include <QCheckBox>
#include <QDir>
#include <QProcess>
#include <qevent.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), calendarData(nullptr)
{
    ui->setupUi(this);
}

MainWindow::MainWindow(CalendarData* sharedData , QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , calendarData(sharedData)
{

    ui->setupUi(this);
    this->setWindowTitle("Calendar 365");

    connect(ui->pushButton_2, &QPushButton::clicked, this, [=]() {
        if (!secondWindow) {
            secondWindow = new secondwindow(sharedData);
        }

        secondWindow->show();
        this->hide();  // Optional: hide main window
    });

    qDebug() << "Starting MainWindow constructor";

    qDebug() << "Calling loadMonth";
    loadMonth();

    qDebug() << "MainWindow fully constructed";


    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::openNoteWindow);

    ui->pushButton->setEnabled(false);

    connect(ui->calendarTable, &QTableWidget::cellClicked, this, &MainWindow::updateButtonState);

    connect(ui->reset, &QPushButton::clicked, this, &MainWindow::resetMonthCalendar);

    connect(ui->saveButton, &QPushButton::clicked, this, [this]() {
        saveCalendar("calendar.json");
    });

    loadCalendar("calendar.json");

    connect(ui->arrowButton1, &QPushButton::clicked, this, &MainWindow::scrollMonthBack);
    connect(ui->arrowButton2, &QPushButton::clicked, this, &MainWindow::scrollMonthForward);


    ui->calendarTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->calendarTable->setSelectionBehavior(QAbstractItemView::SelectItems);

}

MainWindow::~MainWindow()
{
    delete ui;
}


// Save function
void MainWindow::saveCalendar(const QString& filename) {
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

void MainWindow::loadCalendar(const QString& filename) {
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
    loadMonth();
}

void MainWindow::populateCalendarTable(Month& month) {
    selectedNoteButton = nullptr;
    ui->calendarTable->clearContents();

    std::map<int, int> maxNotesPerRow;

    for (int c = 0; c < 7; ++c)
        ui->calendarTable->setColumnWidth(c, 100);
    for (int r = 0; r < ui->calendarTable->rowCount(); ++r)
        ui->calendarTable->setRowHeight(r, 100);

    // Disable all cells initially
    for (int r = 0; r < ui->calendarTable->rowCount(); ++r) {
        for (int c = 0; c < ui->calendarTable->columnCount(); ++c) {
            QTableWidgetItem* emptyItem = new QTableWidgetItem("");
            emptyItem->setFlags(Qt::NoItemFlags);  // Disable selection/editing
            ui->calendarTable->setItem(r, c, emptyItem);

            // Remove any existing cell widgets
            QWidget* existingWidget = ui->calendarTable->cellWidget(r, c);
            if (existingWidget) {
                ui->calendarTable->removeCellWidget(r, c);
                delete existingWidget;
            }
        }
    }

    int weekRow = 0;

    for (Date& date : month.getDates()) {
        int col = 0;
        std::string dow = date.getDayOfWeek();

        if (dow == "Monday") col = 0;
        else if (dow == "Tuesday") col = 1;
        else if (dow == "Wednesday") col = 2;
        else if (dow == "Thursday") col = 3;
        else if (dow == "Friday") col = 4;
        else if (dow == "Saturday") col = 5;
        else if (dow == "Sunday") {
            col = 6;
        } else continue;

        // Create cell widget & layout
        QWidget* cellWidget = new QWidget;
        QVBoxLayout* layout = new QVBoxLayout(cellWidget);
        layout->setContentsMargins(2, 2, 2, 2);
        layout->setSpacing(2);

        // Add the day number label (only once)
        QLabel* numberLabel = new QLabel(QString::number(date.day));
        numberLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(numberLabel);

        // Add all notes for this date
        for (int i = 0; i < date.getDNoteSize(); ++i) {

            const std::string& noteDText = date.getDNote()[i];
            QColor colorD = "";  // default yellow

            if (i < date.getDNoteColor().size()) {
                colorD = date.getDNoteColor()[i];
            }

            QPushButton* noteButtonD = new QPushButton(QString::fromStdString(noteDText));
            noteButtonD->setStyleSheet("background-color: " + colorD.name() + ";");
            noteButtonD->setFlat(true);
            noteButtonD->setFocusPolicy(Qt::NoFocus);
            noteButtonD->setProperty("weekRow", weekRow);
            noteButtonD->setProperty("col", col);
            noteButtonD->setProperty("noteIndex", i);
            layout->addWidget(noteButtonD);

        }

        for (int i = 0; i < date.getNoteSize(); ++i) {

            const std::string& noteText = date.getNote()[i];
            QColor color = "";  // default yellow

            if (i < date.getNoteColor().size()) {
                color = date.getNoteColor()[i];
            }

            QPushButton* noteButton = new QPushButton(QString::fromStdString(noteText));
            noteButton->setStyleSheet("background-color: " + color.name() + ";");
            noteButton->setFlat(true);
            noteButton->setFocusPolicy(Qt::NoFocus);
            noteButton->setProperty("weekRow", weekRow);
            noteButton->setProperty("col", col);
            noteButton->setProperty("noteIndex", i);
            layout->addWidget(noteButton);

            // Connect click to select this note
            connect(noteButton, &QPushButton::clicked, this, [=]() {
                if (selectedNoteButton && selectedNoteButton != noteButton && !selectedNoteButton->parent()) {
                    // The old button was deleted
                    selectedNoteButton = nullptr;
                }
                // Remove border from previously selected
                if (selectedNoteButton && selectedNoteButton != noteButton) {
                    selectedNoteButton->setStyleSheet(selectedNoteButton->styleSheet().replace("border: 2px solid black;", ""));
                }
                selectedNoteButton = noteButton;

                // Add black border to selected
                if (!noteButton->styleSheet().contains("border: 2px solid black;")) {
                    noteButton->setStyleSheet(noteButton->styleSheet() + "border: 2px solid black;");
                }
            });

        }

        //qDebug() << "Placing day" << date.day << "with dow" << QString::fromStdString(date.getDayOfWeek()) << "at col" << col;


        ui->calendarTable->setCellWidget(weekRow, col, cellWidget);

        int notesCount = date.getNoteSize();
        if (maxNotesPerRow.find(weekRow) == maxNotesPerRow.end() || maxNotesPerRow[weekRow] < notesCount) {
            maxNotesPerRow[weekRow] = notesCount;
        }

        // Adjust row height based on number of notes (+1 for day label)

        // Enable this cell for selection/editing
        QTableWidgetItem* item = new QTableWidgetItem(QString::number(date.day));
        item->setTextAlignment(Qt::AlignCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        ui->calendarTable->setItem(weekRow, col, item);

        for (const auto& pair : maxNotesPerRow) {
            int row = pair.first;
            int notesCount = pair.second;
            int newHeight = 60 + 20 * notesCount;
            ui->calendarTable->setRowHeight(row, newHeight);
        }

        if (col == 6) ++weekRow;
    }
}


void MainWindow::loadMonth() {
    QString selectedMonth = ui->monthPushButton->text();
    auto& months = calendarData->getMonths();

    for (Month& m : months) {
        if (QString::fromStdString(m.name) == selectedMonth) {
            populateCalendarTable(m);
            break;
        }
    }
}

void MainWindow::updateButtonState() {
    QTableWidgetItem* currentItem = ui->calendarTable->currentItem();
    bool isEnabled = currentItem && currentItem->flags().testFlag(Qt::ItemIsEnabled);
    ui->pushButton->setEnabled(isEnabled);
}

void MainWindow::openNoteWindow() {
    int row = ui->calendarTable->currentRow();
    int col = ui->calendarTable->currentColumn();

    QString selectedMonth = ui->monthPushButton->text();

    if (selectedMonth.isEmpty()) return;

    for (Month& m : calendarData->getMonths()) {
        if (QString::fromStdString(m.name) == selectedMonth) {
            const std::vector<Date>& dates = m.getDates();

            int weekRow = 0;

            for (const Date& date : dates) {

                int cellCol = 0;
                std::string dow = date.getDayOfWeek();

                if (dow == "Monday") cellCol = 0;
                else if (dow == "Tuesday") cellCol = 1;
                else if (dow == "Wednesday") cellCol = 2;
                else if (dow == "Thursday") cellCol = 3;
                else if (dow == "Friday") cellCol = 4;
                else if (dow == "Saturday") cellCol = 5;
                else if (dow == "Sunday") cellCol = 6;

                if (cellCol == col && weekRow == row) {
                    QDialog* noteDialog = new QDialog(this);
                    noteDialog->setWindowTitle("Customise date");
                    noteDialog->resize(300, 400);

                    QVBoxLayout* layout = new QVBoxLayout(noteDialog);

                    QTextEdit* noteBox = new QTextEdit(noteDialog);
                    QPushButton* colorPickerButton = new QPushButton("Pick Color", noteDialog);
                    QPushButton* confirmButton = new QPushButton("Confirm", noteDialog);

                    QColor selectedColor = Qt::yellow;

                    QCheckBox* everyWeekCheckBox = new QCheckBox("Every week", noteDialog);
                    QCheckBox* everyMonthCheckBox = new QCheckBox("Every month", noteDialog);

                    layout->addWidget(noteBox);
                    layout->addWidget(everyWeekCheckBox);
                    layout->addWidget(everyMonthCheckBox);
                    layout->addWidget(colorPickerButton);
                    layout->addWidget(confirmButton);

                    connect(colorPickerButton, &QPushButton::clicked, this, [=, &selectedColor]() {
                        QColor color = QColorDialog::getColor(selectedColor, noteDialog, "Select Note Color");
                        if (color.isValid()) {
                            selectedColor = color;
                        }
                    });

                    connect(confirmButton, &QPushButton::clicked, this, [=, &m, &selectedColor]() {
                        QString noteText = noteBox->toPlainText();
                        Date* editableDate = m.getDate(date.day);

                        if (noteText.isEmpty()) {
                            QMessageBox::warning(this, "Empty Note", "Please enter a note");
                            return;
                        }

                        bool repeatEveryWeek = everyWeekCheckBox->isChecked();
                        bool repeatEveryMonth = everyMonthCheckBox->isChecked();

                        std::string targetDOW = editableDate ? editableDate->getDayOfWeek() : "";

                        if (editableDate) {
                            if (repeatEveryWeek && repeatEveryMonth) {
                                // Add to all matching weekdays in current month
                                for (Date& d : m.getDates()) {
                                    if (d.getDayOfWeek() == targetDOW) {
                                        d.addNote(noteText.toStdString(), selectedColor);
                                    }
                                }
                            } else {
                                // Just add to the selected date
                                editableDate->addNote(noteText.toStdString(), selectedColor);
                            }
                        }

                        if (repeatEveryMonth) {
                            auto& months = calendarData->getMonths();
                            for (Month& month : months) {
                                // Skip current month if handled above
                                if (month.name == m.name) continue;

                                for (Date& d : month.getDates()) {
                                    if (repeatEveryWeek) {
                                        // Add on matching weekdays in other months
                                        if (d.getDayOfWeek() == targetDOW) {
                                            d.addNote(noteText.toStdString(), selectedColor);
                                        }
                                    } else {
                                        // Add on same day number in other months if only everyMonth is checked
                                        if (editableDate && d.day == editableDate->day) {
                                            d.addNote(noteText.toStdString(), selectedColor);
                                        }
                                    }
                                }
                            }
                        } else if (repeatEveryWeek) {
                            // Repeat every week in current month only
                            if (editableDate) {
                                for (Date& d : m.getDates()) {
                                    if (d.getDayOfWeek() == targetDOW && d.day != editableDate->day) {
                                        d.addNote(noteText.toStdString(), selectedColor);
                                    }
                                }
                            }
                        }

                        noteDialog->accept();
                        populateCalendarTable(m);
                    });


                    noteDialog->exec();
                    return;

                }

                if (cellCol == 6) ++weekRow;
            }
        }
    }

}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Delete) {
        if (!selectedNoteButton) return;

        int weekRow = selectedNoteButton->property("weekRow").toInt();
        int col = selectedNoteButton->property("col").toInt();
        int noteIndex = selectedNoteButton->property("noteIndex").toInt();

        // Find the month
        QString selectedMonth = ui->monthPushButton->text();
        if (selectedMonth.isEmpty()) return;

        for (Month& m : calendarData->getMonths()) {
            if (QString::fromStdString(m.name) == selectedMonth) {
                std::vector<Date>& dates = m.getDates();
                int dayCounter = 0;
                int currentWeekRow = 0;

                for (Date& date : dates) {
                    int dayCol = 0;
                    std::string dow = date.getDayOfWeek();
                    if (dow == "Monday") dayCol = 0;
                    else if (dow == "Tuesday") dayCol = 1;
                    else if (dow == "Wednesday") dayCol = 2;
                    else if (dow == "Thursday") dayCol = 3;
                    else if (dow == "Friday") dayCol = 4;
                    else if (dow == "Saturday") dayCol = 5;
                    else if (dow == "Sunday") dayCol = 6;
                    else continue;

                    if (dayCol == col && currentWeekRow == weekRow) {
                        if (noteIndex >= 0 && noteIndex < (int)date.getNoteSize()) {
                            date.removeNote(noteIndex);
                            date.removeColor(noteIndex);
                        }
                        break;
                    }
                    if (dayCol == 6) currentWeekRow++;
                    dayCounter++;
                }

                break;
            }
        }

        selectedNoteButton = nullptr;

        // Refresh calendar
        loadMonth();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::resetMonthCalendar() {
    // Loop through all months/dates and clear ONLY user-added notes
    for (Month& month : calendarData->getMonths()) {
        for (Date& day : month.getDates()) {

                day.clearUserNotes(); // We'll make this function

        }
    }

    // Redraw the month view
    loadMonth();

}


void MainWindow::updateMonthLabel() {
    ui->monthPushButton->setText(months[currentMonthIndex]);

    // Disable left arrow if at January
    ui->arrowButton1->setEnabled(currentMonthIndex > 0);

    // Disable right arrow if at December
    ui->arrowButton2->setEnabled(currentMonthIndex < months.size() - 1);

    loadMonth();
}

void MainWindow::scrollMonthBack() {
    if (currentMonthIndex > 0) {
        currentMonthIndex--;
        updateMonthLabel();
    }
}

void MainWindow::scrollMonthForward() {
    if (currentMonthIndex < months.size() - 1) {
        currentMonthIndex++;
        updateMonthLabel();
    }
}


