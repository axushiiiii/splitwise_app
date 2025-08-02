
#include "balancecalculator.h"

QVector<BalanceCalculator::Settlement> BalanceCalculator::calculateSettlements(const QMap<int, double>& balances)
{
    QVector<Settlement> settlements;
    QMap<int, double> tempBalances = balances;

    for (auto it = tempBalances.begin(); it != tempBalances.end(); ++it) {
        if (it.value() > 0) {
            for (auto jt = tempBalances.begin(); jt != tempBalances.end(); ++jt) {
                if (jt.value() < 0) {
                    double amount = qMin(it.value(), -jt.value());
                    if (amount > 0.01) {
                        Settlement s{jt.key(), it.key(), amount};
                        settlements.append(s);
                        it.value() -= amount;
                        jt.value() += amount;
                    }
                }
            }
        }
    }
    
    return settlements;
}

QString BalanceCalculator::getSettlementDescription(const QVector<Settlement>& settlements)
{
    QString result;
    for (const auto& s : settlements) {
        result += QString("User %1 owes User %2: $%3\n")
            .arg(s.fromUser)
            .arg(s.toUser)
            .arg(s.amount, 0, 'f', 2);
    }
    return result;
}