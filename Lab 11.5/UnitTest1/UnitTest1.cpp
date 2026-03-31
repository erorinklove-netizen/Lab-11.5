#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// --- СТРУКТУРИ (мають збігатися з основним кодом) ---
enum CarType { TRUCK, PASSENGER };
union Specs { double capacity; char color[20]; };
struct Car {
    char brand[30];
    CarType type;
    char plate[15];
    int serviceLife;
    Specs specs;
};

// --- ФУНКЦІЯ ДЛЯ ТЕСТУВАННЯ ---
// (Ми тестуємо логіку видалення авто, строк яких > 5 років)
int executeRemoveOldCars(const std::string& filename) {
    std::ifstream fin(filename, std::ios::binary);
    if (!fin) return 0;

    std::ofstream fout("temp_test.bin", std::ios::binary);
    Car c;
    int removedCount = 0;

    while (fin.read((char*)&c, sizeof(Car))) {
        if (c.serviceLife <= 5) {
            fout.write((char*)&c, sizeof(Car));
        }
        else {
            removedCount++;
        }
    }
    fin.close();
    fout.close();

    remove(filename.c_str());
    rename("temp_test.bin", filename.c_str());

    return removedCount;
}

namespace UnitTest1
{
    TEST_CLASS(CarSystemTests)
    {
    public:

        TEST_METHOD(TestDeletionLogic)
        {
            // 1. ПІДГОТОВКА (Arrange)
            std::string testFile = "test_data.bin";
            std::ofstream fout(testFile, std::ios::binary);

            // Створюємо 3 машини: одна підлягає видаленню (6 років)
            Car c1 = { "Volvo", TRUCK, "BC1111", 3, {12.5} };   // Залишається
            Car c2 = { "BMW", PASSENGER, "AA2222", 6, {0} };   // ВИДАЛЯЄТЬСЯ (> 5 років)
            strcpy_s(c2.specs.color, "Red");
            Car c3 = { "MAN", TRUCK, "AB3333", 2, {5.0} };     // Залишається

            fout.write((char*)&c1, sizeof(Car));
            fout.write((char*)&c2, sizeof(Car));
            fout.write((char*)&c3, sizeof(Car));
            fout.close();

            // 2. ДІЯ (Act)
            int result = executeRemoveOldCars(testFile);

            // 3. ПЕРЕВІРКА (Assert)
            // Перевіряємо, що видалено саме 1 машину
            Assert::AreEqual(1, result);

            // Перевіряємо, чи залишилося в файлі рівно 2 машини
            std::ifstream fin(testFile, std::ios::binary);
            int countAfter = 0;
            Car temp;
            while (fin.read((char*)&temp, sizeof(Car))) {
                countAfter++;
                // Додаткова перевірка: BMW не має бути в файлі
                Assert::AreNotEqual("BMW", temp.brand);
            }
            fin.close();

            Assert::AreEqual(2, countAfter);

            // Очищення
            remove(testFile.c_str());
        }
    };
}