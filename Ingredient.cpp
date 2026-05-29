#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Visitor

struct Potato;
struct Beetroot;
struct Onion;
struct Mayonnaise;
struct Fish;

struct IngredientVisitor
{
    virtual ~IngredientVisitor() {}

    virtual void visitPotato(Potato const* p) = 0;
    virtual void visitBeetroot(Beetroot const* b) = 0;
    virtual void visitOnion(Onion const* o) = 0;
    virtual void visitMayonnaise(Mayonnaise const* m) = 0;
    virtual void visitFish(Fish const* f) = 0;
};

//  Базовый клас

struct Ingredient
{
    virtual ~Ingredient() {}

    virtual string name() const = 0;

    virtual double caloriesPer100g() const = 0;

    virtual double amount() const = 0;

    virtual void accept(IngredientVisitor* visitor) const = 0;
};

// Ингредиенты 

struct Potato : Ingredient
{
    Potato(double grams)
        : grams_(grams) {
    }

    string name() const {
        return "Картофель";
    }

    double caloriesPer100g() const{
        return 77.0;
    }

    double amount() const{
        return grams_;
    }

    void accept(IngredientVisitor* visitor) const{
        visitor->visitPotato(this);
    }

private:
    double grams_;
};

struct Beetroot : Ingredient
{
    Beetroot(double grams)
        : grams_(grams) {
    }

    string name() const{
        return "Свекла";
    }

    double caloriesPer100g() const{
        return 43.0;
    }

    double amount() const{
        return grams_;
    }

    void accept(IngredientVisitor* visitor) const{
        visitor->visitBeetroot(this);
    }

private:
    double grams_;
};

struct Onion : Ingredient
{
    Onion(double grams)
        : grams_(grams) {
    }

    string name() const{
        return "Лук";
    }

    double caloriesPer100g() const{
        return 40.0;
    }

    double amount() const{
        return grams_;
    }

    void accept(IngredientVisitor* visitor) const{
        visitor->visitOnion(this);
    }

private:
    double grams_;
};

struct Mayonnaise : Ingredient
{
    Mayonnaise(double grams)
        : grams_(grams) {
    }

    string name() const{
        return "Майонез";
    }

    double caloriesPer100g() const{
        return 624.0;
    }

    double amount() const{
        return grams_;
    }

    void accept(IngredientVisitor* visitor) const
    {
        visitor->visitMayonnaise(this);
    }

private:
    double grams_;
};

struct Fish : Ingredient
{
    Fish(double grams)
        : grams_(grams) {
    }

    string name() const{
        return "Рыба";
    }

    double caloriesPer100g() const{ // Лосось
        return 142.0;
    }

    double amount() const{
        return grams_;
    }

    void accept(IngredientVisitor* visitor) const{
        visitor->visitFish(this);
    }

private:
    double grams_;
};

// Visitor вывода состава

struct CompositionPrinter : IngredientVisitor
{
    void visitPotato(Potato const* p){
        cout << p->name()
            << " : "
            << p->amount()
            << " г" << endl;
    }

    void visitBeetroot(Beetroot const* b){
        cout << b->name()
            << " : "
            << b->amount()
            << " г" << endl;
    }

    void visitOnion(Onion const* o){
        cout << o->name()
            << " : "
            << o->amount()
            << " г" << endl;
    }

    void visitMayonnaise(Mayonnaise const* m){
        cout << m->name()
            << " : "
            << m->amount()
            << " г" << endl;
    }

    void visitFish(Fish const* f){
        cout << f->name()
            << " : "
            << f->amount()
            << " г" << endl;
    }
};

// Visitor подсчёта калорий

struct CalorieCounter : IngredientVisitor
{
    double totalCalories = 0.0;

    void visitPotato(Potato const* p){
        totalCalories +=
            p->caloriesPer100g()
            * p->amount() / 100.0;
    }
    void visitBeetroot(Beetroot const* b){
        totalCalories +=
            b->caloriesPer100g()
            * b->amount() / 100.0;
    }

    void visitOnion(Onion const* o){
        totalCalories +=
            o->caloriesPer100g()
            * o->amount() / 100.0;
    }

    void visitMayonnaise(Mayonnaise const* m){
        totalCalories +=
            m->caloriesPer100g()
            * m->amount() / 100.0;
    }

    void visitFish(Fish const* f){
        totalCalories +=
            f->caloriesPer100g()
            * f->amount() / 100.0;
    }
};


struct Recipe
{
    vector<Ingredient*> ingredients;

    ~Recipe()
    {
        for (size_t i = 0; i < ingredients.size(); ++i)
        {
            delete ingredients[i];
        }
    }

    void addIngredient(Ingredient* ing){
        ingredients.push_back(ing);
    }

    void accept(IngredientVisitor* visitor) const{
        for (size_t i = 0; i < ingredients.size(); ++i)
        {
            ingredients[i]->accept(visitor);
        }
    }
};


int main()
{

    setlocale(LC_ALL, "Russian");

    Recipe recipe;

    recipe.addIngredient(new Potato(200));
    recipe.addIngredient(new Beetroot(150));
    recipe.addIngredient(new Onion(50));
    recipe.addIngredient(new Mayonnaise(30));
    recipe.addIngredient(new Fish(250));

    cout << "Состав блюда:" << endl;

    CompositionPrinter printer;

    recipe.accept(&printer);

    CalorieCounter counter;

    recipe.accept(&counter);

    cout << endl;

    cout << "Общая калорийность блюда: "
        << counter.totalCalories
        << " ккал" << endl;

    return 0;
}

