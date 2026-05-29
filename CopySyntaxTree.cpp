#include <iostream>
#include <string>
#include <cmath>
#include <cassert>

using namespace std;

struct Transformer;
struct Number;
struct BinaryOperation;
struct FunctionCall;
struct Variable;

// Базовый класс Expression
struct Expression {
	virtual ~Expression() {}
	virtual double evaluate() const = 0;
	virtual Expression* transform(Transformer* tr) const = 0;
};

// Интерфейс Visitor
struct Transformer {
    virtual ~Transformer() {}
    virtual Expression* transformNumber(Number const*) = 0;
    virtual Expression* transformBinaryOperation(BinaryOperation const*) = 0;
    virtual Expression* transformFunctionCall(FunctionCall const*) = 0;
    virtual Expression* transformVariable(Variable const*) = 0;
};

// Класс Number
struct Number : Expression {
    Number(double value) : value_(value) {}
    double value() const { return value_; }
    double evaluate() const override { return value_; }
    Expression* transform(Transformer* tr) const override {
        return tr->transformNumber(this);
    }
private:
    double value_;
};

// Класс BinaryOperation
struct BinaryOperation : Expression {
    enum {
        PLUS = '+',
        MINUS = '-',
        DIV = '/',
        MUL = '*'
    };

    BinaryOperation(Expression const* left, int op, Expression const *right)
        : left_(left),
          right_(right),
          op_(op)
    {
        assert(left_ && right_);
    }

    ~BinaryOperation() {
        delete left_;
        delete right_;
    }

    double evaluate() const override {
        double left = left_->evaluate();
        double right = right_->evaluate();

        switch (op_) {
        case PLUS:
            return left + right;
        case MINUS:
            return left - right;
        case DIV:
            return left / right;
        case MUL:
            return left * right;
        }
        return 0;
    }

    Expression* transform(Transformer* tr) const override {
        return tr->transformBinaryOperation(this);
    }

    Expression const *left() const { 
        return left_;
    }
    Expression const *right() const {
        return right_;
    }
    int operation() const {
        return op_;
    }

private:
    Expression const *left_;
    Expression const *right_;
    int op_;
};

// Класс FunctionCall
struct FunctionCall : Expression {
    FunctionCall(string const &name, Expression const *arg)
        : name_(name),
          arg_(arg)
    {
        assert(arg_);
        assert(name_ == "sqrt" || name_ == "abs");
    }

    ~FunctionCall() {
        delete arg_;
    }

    double evaluate() const override {
        if (name_ == "sqrt")
            return sqrt(arg_->evaluate());
        return fabs(arg_->evaluate());
    }

    Expression* transform(Transformer *tr) const {
        return tr->transformFunctionCall(this);
    }

    string const &name() const {
        return name_;
    }
    Expression const *arg() const {
        return arg_;
    }

private:
    string const name_;
    Expression const *arg_;
};

// Класс Variable
struct Variable : Expression {
    Variable(string const name) 
        : name_(name) {}

    string const &name() const {
        return name_;
    }

    double evaluate() const {
        return 0.0;
    } 

    Expression* transform(Transformer *tr) const {
        return tr->transformVariable(this);
    }

private:
    string const name_;
};

// Класс CopySyntaxTree
struct CopySyntaxTree : Transformer {
    Expression* transformNumber(Number const *number) {
        return new Number(number->value());
    }

    Expression* transformBinaryOperation(BinaryOperation const *binop) {
        Expression *leftCopy = binop->left()->transform(this);
        Expression *rightCopy = binop->right()->transform(this);
        return new BinaryOperation(
            leftCopy,
            binop->operation(),
            rightCopy);
    }

    Expression* transformFunctionCall(FunctionCall const *fcall) {
        Expression *argCopy = fcall->arg()->transform(this);
        return new FunctionCall(
            fcall->name(),
            argCopy);
    }

    Expression* transformVariable(Variable const *var) {
        return new Variable(var->name());
    }
};

// Класс FoldConstants
struct FoldConstants : Transformer {
    Expression* transformNumber(Number const* number) {
        return new Number(number->value());
    }

    Expression* transformBinaryOperation(BinaryOperation const *binop) {
        Expression *newLeft = binop->left()->transform(this);
        Expression *newRight = binop->right()->transform(this);

        Number *leftNum = dynamic_cast<Number*>(newLeft);
        Number *rightNum = dynamic_cast<Number*>(newRight);

        if (leftNum && rightNum) {
            double result = 0;
            switch (binop->operation()) {
            case BinaryOperation::PLUS:
                result = leftNum->value() + rightNum->value();
                break;
            case BinaryOperation::MINUS:
                result = leftNum->value() - rightNum->value();
                break;
            case BinaryOperation::MUL:
                result = leftNum->value() * rightNum->value();
                break;
            case BinaryOperation::DIV:
                result = leftNum->value() / rightNum->value();
                break;
            }

            delete newLeft;
            delete newRight;

            return new Number(result);
        }

        return new BinaryOperation(
            newLeft,
            binop->operation(),
            newRight);
    }

    Expression* transformFunctionCall(FunctionCall const *fcall) {
        Expression *newArg = fcall->arg()->transform(this);
        Number *argNum = dynamic_cast<Number*>(newArg);

        if (argNum) {
            double result;
            if (fcall->name() == "sqrt")
                result = sqrt(argNum->value());
            else 
                result = fabs(argNum->value());

            delete newArg;
            return new Number(result);
        }

        return new FunctionCall(
            fcall->name(),
            newArg);
    }

    Expression* transformVariable(Variable const *var) {
        return new Variable(var->name());
    }
};


int main() {

    setlocale(LC_ALL, "Russian");

    Number* n32 = new Number(32.0);
    Number* n16 = new Number(16.0);

    BinaryOperation* minus = new BinaryOperation(n32, BinaryOperation::MINUS, n16);

    FunctionCall* callSqrt = new FunctionCall("sqrt", minus);

    Variable* var = new Variable("var");

    BinaryOperation* mult = new BinaryOperation(var, BinaryOperation::MUL, callSqrt);

    FunctionCall* callAbs = new FunctionCall("abs", mult);

    cout << "Исходное выражение: abs(var * sqrt(32.0 - 16.0))" << endl;

    // 1. Копирование дерева
    CopySyntaxTree cst;
    Expression* copiedExpr = callAbs->transform(&cst);
    cout << "Копия вычислена: " << copiedExpr->evaluate() << endl;

    // 2. Свёртка констант
    FoldConstants fc;
    Expression* foldedExpr = callAbs->transform(&fc);
    cout << "После свёртки констант: " << foldedExpr->evaluate() << endl;

    // Очистка памяти
    delete callAbs;       
    delete copiedExpr;
    delete foldedExpr;

    return 0;
}