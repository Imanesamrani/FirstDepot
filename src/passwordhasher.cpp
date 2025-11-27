// passwordhasher.cpp
#include "passwordhasher.h"

QString PasswordHasher::hashPassword(const QString &password) {
    QByteArray passwordData = password.toUtf8();
    QByteArray hash = QCryptographicHash::hash(passwordData, QCryptographicHash::Sha256);
    return QString(hash.toHex());
}

bool PasswordHasher::verifyPassword(const QString &password, const QString &hash) {
    return hashPassword(password) == hash;
}
