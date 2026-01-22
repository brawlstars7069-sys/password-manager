#include "PasswordGenerators.h"
#include <QRandomGenerator>

QString AlphanumericStrategy::generate(int length) {
    const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    QString randomString;
    for(int i=0; i<length; ++i) {
        int index = QRandomGenerator::global()->bounded(possibleCharacters.length());
        randomString.append(possibleCharacters.at(index));
    }
    return randomString;
}

QString ComplexStrategy::generate(int length) {
    const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+");
    QString randomString;
    for(int i=0; i<length; ++i) {
        int index = QRandomGenerator::global()->bounded(possibleCharacters.length());
        randomString.append(possibleCharacters.at(index));
    }
    return randomString;
}

GeneratorContext::GeneratorContext() : strategy(nullptr) {}

GeneratorContext::~GeneratorContext() {
    delete strategy;
}

void GeneratorContext::setStrategy(IPasswordGenerator* newStrategy) {
    if (strategy) delete strategy;
    strategy = newStrategy;
}

QString GeneratorContext::executeStrategy(int length) {
    if (strategy) return strategy->generate(length);
    return "";
}
