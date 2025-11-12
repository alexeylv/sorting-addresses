// sorting addresses.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>


class Address {
private:
    std::string city;
    std::string street;
    int houseNumber;
    int apartmentNumber;

public:
    // Конструктор по умолчанию
    Address() : city(""), street(""), houseNumber(0), apartmentNumber(0) {}

    // Параметризованный конструктор
    Address(const std::string& city, const std::string& street,
        int house, int apartment)
        : city(city), street(street),
        houseNumber(house), apartmentNumber(apartment) {
    }

    std::string get_output_address() const {
        return city + ", " + street + ", " +
            std::to_string(houseNumber) + ", " +
            std::to_string(apartmentNumber);
    }

    bool city_less_than(const Address& other) const {
        return city < other.city;
    }
};

void sort(Address* addresses, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (!addresses[j].city_less_than(addresses[j + 1])) {
                Address temp = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = temp;
            }
        }
    }
}

int main() {

    setlocale(LC_ALL, "Rus");  // Для корректного отображения кириллицы
    std::ifstream inputFile("in.txt");
    if (!inputFile.is_open()) {
        std::cerr << "Ошибка: не удалось открыть in.txt" << std::endl;
        return 1;
    }

    int N;
    inputFile >> N;
    inputFile.ignore();

    Address* addresses = new Address[N];  // Теперь компилируется

    for (int i = 0; i < N; ++i) {
        std::string city, street;
        int house, apartment;
        std::getline(inputFile, city);
        std::getline(inputFile, street);
        inputFile >> house >> apartment;
        inputFile.ignore();
        addresses[i] = Address(city, street, house, apartment);
    }
    inputFile.close();

    sort(addresses, N);

    std::ofstream outputFile("out.txt");
    if (!outputFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать out.txt" << std::endl;
        delete[] addresses;
        return 1;
    }

    outputFile << N << std::endl;
    for (int i = 0; i < N; ++i) {
        outputFile << addresses[i].get_output_address() << std::endl;
    }
    outputFile.close();
    delete[] addresses;

    std::cout << "Готово!" << std::endl;
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
