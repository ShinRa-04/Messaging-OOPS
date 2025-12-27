#include "timestamp.h"
#include <QDateTime>

QString Timestamp::now() {
    return QDateTime::currentDateTimeUtc().toString(Qt::ISODate);
}
