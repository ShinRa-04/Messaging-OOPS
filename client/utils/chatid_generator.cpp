#include "chatid_generator.h"
#include <QRandomGenerator>

QString ChatIdGenerator::generate(int n) {
    const QString chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    QString out;
    out.reserve(n);
    for (int i = 0; i < n; ++i)
        out.append(chars.at(QRandomGenerator::global()->bounded(chars.size())));
    return out;
}
