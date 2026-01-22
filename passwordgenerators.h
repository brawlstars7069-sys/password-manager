#ifndef PASSWORDGENERATORS_H
#define PASSWORDGENERATORS_H

#include <QString>

// PATTERN: STRATEGY

// Интерфейс
class IPasswordGenerator {
public:
    virtual ~IPasswordGenerator() {}
    virtual QString generate(int length) = 0;
    virtual QString getName() const = 0;
};

// Стратегия 1
class AlphanumericStrategy : public IPasswordGenerator {
public:
    QString generate(int length) override;
    QString getName() const override { return "Только буквы и цифры"; }
};

// Стратегия 2
class ComplexStrategy : public IPasswordGenerator {
public:
    QString generate(int length) override;
    QString getName() const override { return "Сложный (со спецсимволами)"; }
};

// Контекст
class GeneratorContext {
private:
    IPasswordGenerator* strategy;
public:
    GeneratorContext();
    ~GeneratorContext();

    void setStrategy(IPasswordGenerator* newStrategy);
    QString executeStrategy(int length);
};

#endif // PASSWORDGENERATORS_H
