#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    User(int id, const QString& username, const QString& email);
    
    int getId() const { return id; }
    QString getUsername() const { return username; }
    QString getEmail() const { return email; }

private:
    int id;
    QString username;
    QString email;
};

#endif // USER_H