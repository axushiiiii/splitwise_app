#include "userprofile.h"

UserProfile::UserProfile(int userId, QWidget *parent)
    : QDialog(parent), userId(userId)
{
    setWindowTitle("User Profile");
    setMinimumWidth(300);
    setupUI();
}

UserProfile::~UserProfile()
{
}

void UserProfile::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Create and style the heading
    QLabel *heading = new QLabel("User Profile", this);
    heading->setStyleSheet("font-size: 18px; font-weight: bold; margin-bottom: 10px;");
    layout->addWidget(heading);

    // Create label for user info
    userInfoLabel = new QLabel(this);
    userInfoLabel->setStyleSheet("font-size: 14px; margin: 5px;");
    layout->addWidget(userInfoLabel);

    // Fetch user data
    QSqlQuery query;
    query.prepare("SELECT username, email FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next())
    {
        QString username = query.value(0).toString();
        QString email = query.value(1).toString();

        // Format and display user info
        QString userInfo = QString("Username: %1\nEmail: %2")
                               .arg(username)
                               .arg(email);
        userInfoLabel->setText(userInfo);
    }

    // Add some spacing at the bottom
    layout->addStretch();
}