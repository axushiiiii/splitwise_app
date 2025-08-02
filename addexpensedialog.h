#ifndef ADDEXPENSEDIALOG_H
#define ADDEXPENSEDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QVector>
#include <QDateTime>
#include <QSqlQuery>
#include <QMessageBox>
#include <QMap> // Add this line

struct SplitDetail
{
    int userId;
    double share;
};

class AddExpenseDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddExpenseDialog(int groupId, QWidget *parent = nullptr);
    double getAmount() const { return amountInput->value(); }
    QString getDescription() const { return descriptionInput->text(); }
    QMap<int, double> getSplits() const;
    int getPayerId() const { return payerComboBox->currentData().toInt(); }

private slots:
    void accept() override;
    void onSplitTypeChanged(int index);

private:
    void setupUI();
    void loadGroupMembers();
    void calculateSplits(); // Add this helper method

    int groupId;
    double amount;
    QString description;
    QDoubleSpinBox *amountInput;
    QLineEdit *descriptionInput;
    QComboBox *splitTypeCombo;
    QComboBox *payerComboBox;
    QVector<QCheckBox *> memberCheckboxes;
    QWidget *splitDetailsWidget;
    QMap<int, QDoubleSpinBox *> splitInputs;
    QMap<int, QString> groupMembers;
    QVector<int> splitWith;
    QVector<SplitDetail> splitDetails;
    QVBoxLayout *splitsLayout;
};

#endif