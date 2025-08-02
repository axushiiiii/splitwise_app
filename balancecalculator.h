
#ifndef BALANCECALCULATOR_H
#define BALANCECALCULATOR_H

#include <QMap>
#include <QPair>
#include <QString>

class BalanceCalculator {
public:
    struct Settlement {
        int fromUser;
        int toUser;
        double amount;
    };

    static QVector<Settlement> calculateSettlements(const QMap<int, double>& balances);
    static QString getSettlementDescription(const QVector<Settlement>& settlements);
};

#endif // BALANCECALCULATOR_H