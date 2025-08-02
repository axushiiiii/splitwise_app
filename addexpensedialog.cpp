#include "addexpensedialog.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QScrollArea>
#include <QLabel>

AddExpenseDialog::AddExpenseDialog(int groupId, QWidget *parent)
    : QDialog(parent),
      groupId(groupId),
      amount(0),
      description(""),
      amountInput(nullptr),
      descriptionInput(nullptr),
      splitTypeCombo(nullptr),
      payerComboBox(nullptr),
      splitDetailsWidget(nullptr)
{
    setupUI();
    loadGroupMembers();
}

void AddExpenseDialog::setupUI()
{
    setWindowTitle("Add Expense");
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Amount input
    layout->addWidget(new QLabel("Amount:"));
    amountInput = new QDoubleSpinBox;
    amountInput->setRange(0.01, 1000000.00);
    layout->addWidget(amountInput);

    // Description input
    layout->addWidget(new QLabel("Description:"));
    descriptionInput = new QLineEdit;
    layout->addWidget(descriptionInput);

    // Split type selector
    layout->addWidget(new QLabel("Split Type:"));
    splitTypeCombo = new QComboBox;
    splitTypeCombo->addItem("Split Equally");
    splitTypeCombo->addItem("Split by Percentage");
    splitTypeCombo->addItem("Split by Exact Amounts");
    connect(splitTypeCombo, SIGNAL(currentIndexChanged(int)),
            this, SLOT(onSplitTypeChanged(int)));
    layout->addWidget(splitTypeCombo);

    // Add payer selector
    layout->addWidget(new QLabel("Paid by:"));
    payerComboBox = new QComboBox;

    QSqlQuery query;
    query.prepare("SELECT u.id, u.username FROM users u "
                  "JOIN group_members gm ON u.id = gm.user_id "
                  "WHERE gm.group_id = ?");
    query.addBindValue(groupId);

    if (query.exec())
    {
        while (query.next())
        {
            int userId = query.value(0).toInt();
            QString username = query.value(1).toString();
            payerComboBox->addItem(username, userId);
        }
    }

    layout->addWidget(payerComboBox);

    // Members section
    layout->addWidget(new QLabel("Split with:"));
    QScrollArea *scrollArea = new QScrollArea;
    QWidget *scrollContent = new QWidget;
    auto *membersLayout = new QVBoxLayout(scrollContent); // Use auto* and fix unused warning
    Q_UNUSED(membersLayout);                              // Mark as intentionally unused if really not needed
    scrollArea->setWidget(scrollContent);
    scrollArea->setWidgetResizable(true);
    layout->addWidget(scrollArea);

    // Split details widget placeholder
    splitDetailsWidget = new QWidget;
    layout->addWidget(splitDetailsWidget);

    // Buttons
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted,
            this, &AddExpenseDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected,
            this, &AddExpenseDialog::reject);
    layout->addWidget(buttonBox);
}

void AddExpenseDialog::loadGroupMembers()
{
    QSqlQuery query;
    query.prepare("SELECT u.id, u.username FROM users u "
                  "JOIN group_members gm ON u.id = gm.user_id "
                  "WHERE gm.group_id = ?");
    query.addBindValue(groupId);

    if (query.exec())
    {
        while (query.next())
        {
            int userId = query.value(0).toInt();
            QString username = query.value(1).toString();
            groupMembers[userId] = username;

            QCheckBox *checkbox = new QCheckBox(username);
            checkbox->setProperty("userId", userId);
            memberCheckboxes.append(checkbox);
            dynamic_cast<QVBoxLayout *>(layout())->insertWidget(
                layout()->count() - 1, checkbox);
        }
    }
}

void AddExpenseDialog::onSplitTypeChanged(int index)
{
    // Clear existing split inputs
    splitInputs.clear();
    if (splitDetailsWidget)
    {
        delete splitDetailsWidget;
    }

    splitDetailsWidget = new QWidget;
    QVBoxLayout *detailsLayout = new QVBoxLayout(splitDetailsWidget);

    double totalAmount = amountInput->value();
    int checkedCount = 0;
    for (auto checkbox : memberCheckboxes)
    {
        if (checkbox->isChecked())
            checkedCount++;
    }

    for (auto checkbox : memberCheckboxes)
    {
        if (checkbox->isChecked())
        {
            int userId = checkbox->property("userId").toInt();
            QHBoxLayout *row = new QHBoxLayout;
            row->addWidget(new QLabel(checkbox->text()));

            QDoubleSpinBox *input = new QDoubleSpinBox;

            switch (index)
            {
            case 0: // Equal split
                input->setValue(totalAmount / checkedCount);
                input->setReadOnly(true);
                break;
            case 1: // Percentage split
                input->setValue(100.0 / checkedCount);
                input->setRange(0, 100);
                input->setSuffix("%");
                break;
            case 2: // Exact amounts
                input->setValue(totalAmount / checkedCount);
                input->setRange(0, totalAmount);
                input->setPrefix("$");
                break;
            }

            splitInputs[userId] = input;
            row->addWidget(input);
            detailsLayout->addLayout(row);
        }
    }

    dynamic_cast<QVBoxLayout *>(layout())->insertWidget(
        layout()->count() - 1, splitDetailsWidget);
}

void AddExpenseDialog::accept()
{
    amount = amountInput->value();
    description = descriptionInput->text();

    if (amount <= 0 || description.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please fill all fields");
        return;
    }

    splitWith.clear();
    splitDetails.clear();

    // Calculate shares based on split type
    double totalPercent = 0;
    double totalShare = 0;

    // First collect selected members
    for (auto checkbox : memberCheckboxes)
    {
        if (checkbox->isChecked())
        {
            splitWith.append(checkbox->property("userId").toInt());
        }
    }

    if (splitWith.isEmpty())
    {
        QMessageBox::warning(this, "Error", "Please select at least one person to split with");
        return;
    }

    // Handle different split types
    switch (splitTypeCombo->currentIndex())
    {
    case 0: // Equal split
    {
        double share = amount / splitWith.size();
        for (int userId : splitWith)
        {
            SplitDetail detail;
            detail.userId = userId;
            detail.share = share;
            splitDetails.append(detail);
        }
        break;
    }

    case 1: // Percentage split
    {
        for (auto it = splitInputs.begin(); it != splitInputs.end(); ++it)
        {
            totalPercent += it.value()->value();
        }

        if (qAbs(totalPercent - 100.0) > 0.01)
        {
            QMessageBox::warning(this, "Error", "Percentages must sum to 100%");
            return;
        }

        for (auto it = splitInputs.begin(); it != splitInputs.end(); ++it)
        {
            SplitDetail detail;
            detail.userId = it.key();
            detail.share = (amount * it.value()->value()) / 100.0;
            splitDetails.append(detail);
        }
        break;
    }

    case 2: // Exact amounts
    {
        for (auto it = splitInputs.begin(); it != splitInputs.end(); ++it)
        {
            totalShare += it.value()->value();
        }

        if (qAbs(totalShare - amount) > 0.01)
        {
            QMessageBox::warning(this, "Error", "Amounts must sum to total");
            return;
        }

        for (auto it = splitInputs.begin(); it != splitInputs.end(); ++it)
        {
            SplitDetail detail;
            detail.userId = it.key();
            detail.share = it.value()->value();
            splitDetails.append(detail);
        }
        break;
    }
    }

    QDialog::accept();
}

QMap<int, double> AddExpenseDialog::getSplits() const
{
    QMap<int, double> splits;
    QString splitType = splitTypeCombo->currentText();

    if (splitType == "Split Equally")
    {
        int numMembers = 0;
        for (auto checkbox : memberCheckboxes)
        {
            if (checkbox->isChecked())
            {
                numMembers++;
            }
        }

        // Calculate equal percentage for each member
        double equalPercentage = 100.0 / numMembers;

        for (auto checkbox : memberCheckboxes)
        {
            if (checkbox->isChecked())
            {
                int userId = checkbox->property("userId").toInt();
                splits[userId] = equalPercentage;
            }
        }
    }
    else
    {
        // For percentage and exact amount splits
        for (auto it = splitInputs.begin(); it != splitInputs.end(); ++it)
        {
            if (splitType == "Split by Percentage")
            {
                splits[it.key()] = it.value()->value();
            }
            else
            { // Split by Exact Amounts
                // Convert exact amount to percentage
                splits[it.key()] = (it.value()->value() / amount) * 100.0;
            }
        }
    }

    return splits;
}
