#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <iomanip>

using namespace std;

const map<string, double> PRICES =
{
    {"яблочный", 150},
    {"апельсиновый", 170},
    {"абрикосовый", 160},
    {"грушевый", 155},
    {"томатный", 120},
    {"луковый", 90},
    {"огуречный", 110},
    {"чесночный", 85},
    {"петрушечный", 95}
};

//  товары
const map<string, vector<string>> CATEGORIES =
{
    {"Фруктовые", {"яблочный", "апельсиновый", "абрикосовый", "грушевый"}},
    {"Овощные", {"томатный", "луковый", "огуречный"}},
    {"Чаи", {"чесночный", "петрушечный"}}
};

// скидоки
const double DISCOUNT_PARSLEY_TEA = 0.05;
const double DISCOUNT_TOTAL = 0.13;
const double TOTAL_THRESHOLD = 2000;
const int ONION_FREE_PER = 4;

int main()
{
    map<string, int> order;
    double total = 0;
    double totalDiscount = 0;

    cout << "=== Добро пожаловать в магазин 'Соки Никиты'! ===\n";

    for (const auto& category : CATEGORIES) {
        cout << "\n--- " << category.first << " соки ---\n";
        cout << "Ассортимент:\n";

        // Вывод ассортимента
        for (size_t i = 0; i < category.second.size(); ++i) {
            cout << i + 1 << ". " << category.second[i] << " - "
                << PRICES.at(category.second[i]) << " руб/литр\n";
        }

        cout << "0. Пропустить категорию\n";

        bool categoryFinished = false;
        while (!categoryFinished) {
            int choice;
            cout << "Выберите напиток (0 для завершения категории): ";
            cin >> choice;

            if (choice == 0) {
                categoryFinished = true;
                continue;
            }

            if (choice < 1 || choice > static_cast<int>(category.second.size())) {
                cout << "Неверный выбор!\n";
                continue;
            }

            string selectedDrink = category.second[choice - 1];
            int quantity;
            cout << "Введите количество литров для " << selectedDrink << ": ";
            cin >> quantity;

            if (quantity < 0) {
                cout << "Количество не может быть отрицательным!\n";
                continue;
            }

            order[selectedDrink] += quantity;
            cout << "Добавлено: " << quantity << " л " << selectedDrink << "\n";
        }
    }

    // Базовая стоимость
    for (const auto& item : order) {
        if (item.second > 0) {
            double itemTotal = item.second * PRICES.at(item.first);
            total += itemTotal;
            cout << item.first << ": " << item.second << " л × "
                << PRICES.at(item.first) << " руб = " << itemTotal << " руб\n";
        }
    }

    // Применение скидок
    cout << "\n=== Применение скидок ===\n";

    // Скидка на петрушечный чай
    if (order.count("петрушечный") && order["петрушечный"] >= 3) {
        double parsleyTotal = order["петрушечный"] * PRICES.at("петрушечный");
        double discount = parsleyTotal * DISCOUNT_PARSLEY_TEA;
        totalDiscount += discount;
        cout << "Скидка 5% на петрушечный чай: -" << discount << " руб\n";
    }

    // Скидка "каждый 4-й луковый сок бесплатно"
    if (order.count("луковый") && order["луковый"] >= ONION_FREE_PER) {
        int freeLiters = order["луковый"] / ONION_FREE_PER;
        double discount = freeLiters * PRICES.at("луковый");
        totalDiscount += discount;
        cout << "Скидка 'каждый 4-й луковый сок бесплатно': -" << discount << " руб\n";
    }

    // Общая скидка при превышении порога
    double totalAfterDiscounts = total - totalDiscount;
    if (totalAfterDiscounts > TOTAL_THRESHOLD) {
        double discount = totalAfterDiscounts * DISCOUNT_TOTAL;
        totalDiscount += discount;
        cout << "Общая скидка 13%: -" << discount << " руб\n";
    }

    // Итоги
    cout << "\n=== Итоговая сумма ===\n";
    cout << "Общая стоимость: " << total << " руб\n";
    if (totalDiscount > 0) {
        cout << "Общая скидка: " << totalDiscount << " руб\n";
        cout << "Итоговая сумма к оплате: " << total - totalDiscount << " руб\n";
    }
    else {
        cout << "Скидки не применены\n";
        cout << "Итоговая сумма к оплате: " << total << " руб\n";
    }

    cout << "\nСпасибо за покупку!\n";

    return 0;
}