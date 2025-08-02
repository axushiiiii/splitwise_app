/********************************************************************************
** Form generated from reading UI file 'addexpensedialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDEXPENSEDIALOG_H
#define UI_ADDEXPENSEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AddExpenseDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QDoubleSpinBox *amountSpinBox;
    QLabel *label_2;
    QLineEdit *descriptionLineEdit;
    QLabel *label_3;
    QScrollArea *membersArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *membersLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *AddExpenseDialog)
    {
        if (AddExpenseDialog->objectName().isEmpty())
            AddExpenseDialog->setObjectName("AddExpenseDialog");
        AddExpenseDialog->resize(400, 300);
        verticalLayout = new QVBoxLayout(AddExpenseDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(AddExpenseDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        amountSpinBox = new QDoubleSpinBox(AddExpenseDialog);
        amountSpinBox->setObjectName("amountSpinBox");
        amountSpinBox->setMinimum(0.010000000000000);
        amountSpinBox->setMaximum(1000000.000000000000000);

        verticalLayout->addWidget(amountSpinBox);

        label_2 = new QLabel(AddExpenseDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        descriptionLineEdit = new QLineEdit(AddExpenseDialog);
        descriptionLineEdit->setObjectName("descriptionLineEdit");

        verticalLayout->addWidget(descriptionLineEdit);

        label_3 = new QLabel(AddExpenseDialog);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        membersArea = new QScrollArea(AddExpenseDialog);
        membersArea->setObjectName("membersArea");
        membersArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        membersLayout = new QVBoxLayout(scrollAreaWidgetContents);
        membersLayout->setObjectName("membersLayout");
        membersArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(membersArea);

        buttonBox = new QDialogButtonBox(AddExpenseDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(AddExpenseDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, AddExpenseDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, AddExpenseDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(AddExpenseDialog);
    } // setupUi

    void retranslateUi(QDialog *AddExpenseDialog)
    {
        AddExpenseDialog->setWindowTitle(QCoreApplication::translate("AddExpenseDialog", "Add Expense", nullptr));
        label->setText(QCoreApplication::translate("AddExpenseDialog", "Amount:", nullptr));
        label_2->setText(QCoreApplication::translate("AddExpenseDialog", "Description:", nullptr));
        label_3->setText(QCoreApplication::translate("AddExpenseDialog", "Split with:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddExpenseDialog: public Ui_AddExpenseDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDEXPENSEDIALOG_H
