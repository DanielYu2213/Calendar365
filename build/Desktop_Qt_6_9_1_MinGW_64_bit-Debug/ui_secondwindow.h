/********************************************************************************
** Form generated from reading UI file 'secondwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECONDWINDOW_H
#define UI_SECONDWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_secondwindow
{
public:
    QWidget *centralwidget;
    QTableWidget *timeTable;
    QPushButton *arrowButton2;
    QPushButton *arrowButton1;
    QPushButton *monthView;
    QPushButton *addButton;
    QPushButton *datePushButton;
    QPushButton *reset;
    QPushButton *saveButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *secondwindow)
    {
        if (secondwindow->objectName().isEmpty())
            secondwindow->setObjectName("secondwindow");
        secondwindow->resize(800, 852);
        centralwidget = new QWidget(secondwindow);
        centralwidget->setObjectName("centralwidget");
        timeTable = new QTableWidget(centralwidget);
        if (timeTable->columnCount() < 7)
            timeTable->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        timeTable->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        if (timeTable->rowCount() < 49)
            timeTable->setRowCount(49);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(0, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(1, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(2, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(3, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(4, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(5, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(6, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(7, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(8, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(9, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(10, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(11, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(12, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(13, __qtablewidgetitem20);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(14, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(15, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(16, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(17, __qtablewidgetitem24);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(18, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(19, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(20, __qtablewidgetitem27);
        QTableWidgetItem *__qtablewidgetitem28 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(21, __qtablewidgetitem28);
        QTableWidgetItem *__qtablewidgetitem29 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(22, __qtablewidgetitem29);
        QTableWidgetItem *__qtablewidgetitem30 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(23, __qtablewidgetitem30);
        QTableWidgetItem *__qtablewidgetitem31 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(24, __qtablewidgetitem31);
        QTableWidgetItem *__qtablewidgetitem32 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(25, __qtablewidgetitem32);
        QTableWidgetItem *__qtablewidgetitem33 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(26, __qtablewidgetitem33);
        QTableWidgetItem *__qtablewidgetitem34 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(27, __qtablewidgetitem34);
        QTableWidgetItem *__qtablewidgetitem35 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(28, __qtablewidgetitem35);
        QTableWidgetItem *__qtablewidgetitem36 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(29, __qtablewidgetitem36);
        QTableWidgetItem *__qtablewidgetitem37 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(30, __qtablewidgetitem37);
        QTableWidgetItem *__qtablewidgetitem38 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(31, __qtablewidgetitem38);
        QTableWidgetItem *__qtablewidgetitem39 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(32, __qtablewidgetitem39);
        QTableWidgetItem *__qtablewidgetitem40 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(33, __qtablewidgetitem40);
        QTableWidgetItem *__qtablewidgetitem41 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(34, __qtablewidgetitem41);
        QTableWidgetItem *__qtablewidgetitem42 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(35, __qtablewidgetitem42);
        QTableWidgetItem *__qtablewidgetitem43 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(36, __qtablewidgetitem43);
        QTableWidgetItem *__qtablewidgetitem44 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(37, __qtablewidgetitem44);
        QTableWidgetItem *__qtablewidgetitem45 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(38, __qtablewidgetitem45);
        QTableWidgetItem *__qtablewidgetitem46 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(39, __qtablewidgetitem46);
        QTableWidgetItem *__qtablewidgetitem47 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(40, __qtablewidgetitem47);
        QTableWidgetItem *__qtablewidgetitem48 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(41, __qtablewidgetitem48);
        QTableWidgetItem *__qtablewidgetitem49 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(42, __qtablewidgetitem49);
        QTableWidgetItem *__qtablewidgetitem50 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(43, __qtablewidgetitem50);
        QTableWidgetItem *__qtablewidgetitem51 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(44, __qtablewidgetitem51);
        QTableWidgetItem *__qtablewidgetitem52 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(45, __qtablewidgetitem52);
        QTableWidgetItem *__qtablewidgetitem53 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(46, __qtablewidgetitem53);
        QTableWidgetItem *__qtablewidgetitem54 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(47, __qtablewidgetitem54);
        QTableWidgetItem *__qtablewidgetitem55 = new QTableWidgetItem();
        timeTable->setVerticalHeaderItem(48, __qtablewidgetitem55);
        timeTable->setObjectName("timeTable");
        timeTable->setGeometry(QRect(10, 104, 751, 701));
        timeTable->setAutoScroll(true);
        arrowButton2 = new QPushButton(centralwidget);
        arrowButton2->setObjectName("arrowButton2");
        arrowButton2->setGeometry(QRect(280, 54, 61, 41));
        arrowButton1 = new QPushButton(centralwidget);
        arrowButton1->setObjectName("arrowButton1");
        arrowButton1->setGeometry(QRect(10, 52, 61, 41));
        monthView = new QPushButton(centralwidget);
        monthView->setObjectName("monthView");
        monthView->setGeometry(QRect(10, 18, 80, 24));
        addButton = new QPushButton(centralwidget);
        addButton->setObjectName("addButton");
        addButton->setGeometry(QRect(680, 68, 81, 24));
        datePushButton = new QPushButton(centralwidget);
        datePushButton->setObjectName("datePushButton");
        datePushButton->setGeometry(QRect(90, 54, 171, 41));
        reset = new QPushButton(centralwidget);
        reset->setObjectName("reset");
        reset->setGeometry(QRect(680, 36, 80, 24));
        saveButton = new QPushButton(centralwidget);
        saveButton->setObjectName("saveButton");
        saveButton->setGeometry(QRect(680, 4, 81, 24));
        secondwindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(secondwindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
        secondwindow->setMenuBar(menubar);
        statusbar = new QStatusBar(secondwindow);
        statusbar->setObjectName("statusbar");
        secondwindow->setStatusBar(statusbar);

        retranslateUi(secondwindow);

        QMetaObject::connectSlotsByName(secondwindow);
    } // setupUi

    void retranslateUi(QMainWindow *secondwindow)
    {
        secondwindow->setWindowTitle(QCoreApplication::translate("secondwindow", "MainWindow", nullptr));
        QTableWidgetItem *___qtablewidgetitem = timeTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("secondwindow", "Monday", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = timeTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("secondwindow", "Tuesday", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = timeTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("secondwindow", "Wednesday", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = timeTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("secondwindow", "Thursday", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = timeTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("secondwindow", "Friday ", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = timeTable->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("secondwindow", "Saturday", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = timeTable->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("secondwindow", "Sunday", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = timeTable->verticalHeaderItem(0);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("secondwindow", "00:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = timeTable->verticalHeaderItem(1);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("secondwindow", "00:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = timeTable->verticalHeaderItem(2);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("secondwindow", "01:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = timeTable->verticalHeaderItem(3);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("secondwindow", "01:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = timeTable->verticalHeaderItem(4);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("secondwindow", "02:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = timeTable->verticalHeaderItem(5);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("secondwindow", "02:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = timeTable->verticalHeaderItem(6);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("secondwindow", "03:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = timeTable->verticalHeaderItem(7);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("secondwindow", "03:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = timeTable->verticalHeaderItem(8);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("secondwindow", "04:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = timeTable->verticalHeaderItem(9);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("secondwindow", "04:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = timeTable->verticalHeaderItem(10);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("secondwindow", "05:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = timeTable->verticalHeaderItem(11);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("secondwindow", "05:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = timeTable->verticalHeaderItem(12);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("secondwindow", "06:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = timeTable->verticalHeaderItem(13);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("secondwindow", "06:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = timeTable->verticalHeaderItem(14);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("secondwindow", "07:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = timeTable->verticalHeaderItem(15);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("secondwindow", "07:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = timeTable->verticalHeaderItem(16);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("secondwindow", "08:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = timeTable->verticalHeaderItem(17);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("secondwindow", "08:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = timeTable->verticalHeaderItem(18);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("secondwindow", "09:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = timeTable->verticalHeaderItem(19);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("secondwindow", "09:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem27 = timeTable->verticalHeaderItem(20);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("secondwindow", "10:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem28 = timeTable->verticalHeaderItem(21);
        ___qtablewidgetitem28->setText(QCoreApplication::translate("secondwindow", "10:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem29 = timeTable->verticalHeaderItem(22);
        ___qtablewidgetitem29->setText(QCoreApplication::translate("secondwindow", "11:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem30 = timeTable->verticalHeaderItem(23);
        ___qtablewidgetitem30->setText(QCoreApplication::translate("secondwindow", "11:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem31 = timeTable->verticalHeaderItem(24);
        ___qtablewidgetitem31->setText(QCoreApplication::translate("secondwindow", "12:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem32 = timeTable->verticalHeaderItem(25);
        ___qtablewidgetitem32->setText(QCoreApplication::translate("secondwindow", "12:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem33 = timeTable->verticalHeaderItem(26);
        ___qtablewidgetitem33->setText(QCoreApplication::translate("secondwindow", "13:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem34 = timeTable->verticalHeaderItem(27);
        ___qtablewidgetitem34->setText(QCoreApplication::translate("secondwindow", "13:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem35 = timeTable->verticalHeaderItem(28);
        ___qtablewidgetitem35->setText(QCoreApplication::translate("secondwindow", "14:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem36 = timeTable->verticalHeaderItem(29);
        ___qtablewidgetitem36->setText(QCoreApplication::translate("secondwindow", "14:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem37 = timeTable->verticalHeaderItem(30);
        ___qtablewidgetitem37->setText(QCoreApplication::translate("secondwindow", "15:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem38 = timeTable->verticalHeaderItem(31);
        ___qtablewidgetitem38->setText(QCoreApplication::translate("secondwindow", "15:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem39 = timeTable->verticalHeaderItem(32);
        ___qtablewidgetitem39->setText(QCoreApplication::translate("secondwindow", "16:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem40 = timeTable->verticalHeaderItem(33);
        ___qtablewidgetitem40->setText(QCoreApplication::translate("secondwindow", "16:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem41 = timeTable->verticalHeaderItem(34);
        ___qtablewidgetitem41->setText(QCoreApplication::translate("secondwindow", "17:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem42 = timeTable->verticalHeaderItem(35);
        ___qtablewidgetitem42->setText(QCoreApplication::translate("secondwindow", "17:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem43 = timeTable->verticalHeaderItem(36);
        ___qtablewidgetitem43->setText(QCoreApplication::translate("secondwindow", "18:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem44 = timeTable->verticalHeaderItem(37);
        ___qtablewidgetitem44->setText(QCoreApplication::translate("secondwindow", "18:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem45 = timeTable->verticalHeaderItem(38);
        ___qtablewidgetitem45->setText(QCoreApplication::translate("secondwindow", "19:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem46 = timeTable->verticalHeaderItem(39);
        ___qtablewidgetitem46->setText(QCoreApplication::translate("secondwindow", "19:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem47 = timeTable->verticalHeaderItem(40);
        ___qtablewidgetitem47->setText(QCoreApplication::translate("secondwindow", "20:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem48 = timeTable->verticalHeaderItem(41);
        ___qtablewidgetitem48->setText(QCoreApplication::translate("secondwindow", "20:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem49 = timeTable->verticalHeaderItem(42);
        ___qtablewidgetitem49->setText(QCoreApplication::translate("secondwindow", "21:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem50 = timeTable->verticalHeaderItem(43);
        ___qtablewidgetitem50->setText(QCoreApplication::translate("secondwindow", "21:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem51 = timeTable->verticalHeaderItem(44);
        ___qtablewidgetitem51->setText(QCoreApplication::translate("secondwindow", "22:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem52 = timeTable->verticalHeaderItem(45);
        ___qtablewidgetitem52->setText(QCoreApplication::translate("secondwindow", "22:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem53 = timeTable->verticalHeaderItem(46);
        ___qtablewidgetitem53->setText(QCoreApplication::translate("secondwindow", "23:00", nullptr));
        QTableWidgetItem *___qtablewidgetitem54 = timeTable->verticalHeaderItem(47);
        ___qtablewidgetitem54->setText(QCoreApplication::translate("secondwindow", "23:30", nullptr));
        QTableWidgetItem *___qtablewidgetitem55 = timeTable->verticalHeaderItem(48);
        ___qtablewidgetitem55->setText(QCoreApplication::translate("secondwindow", "00:00", nullptr));
        arrowButton2->setText(QCoreApplication::translate("secondwindow", ">", nullptr));
        arrowButton1->setText(QCoreApplication::translate("secondwindow", "<", nullptr));
        monthView->setText(QCoreApplication::translate("secondwindow", "Month view", nullptr));
        addButton->setText(QCoreApplication::translate("secondwindow", "Add +", nullptr));
        datePushButton->setText(QCoreApplication::translate("secondwindow", "30/12/2025 - 5/1/2026", nullptr));
        reset->setText(QCoreApplication::translate("secondwindow", "Reset", nullptr));
        saveButton->setText(QCoreApplication::translate("secondwindow", "Save", nullptr));
    } // retranslateUi

};

namespace Ui {
    class secondwindow: public Ui_secondwindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
