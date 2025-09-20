#include <iostream>

const int MIN_RAND = -100;
const int MAX_RAND = 100;

template <typename T,  const size_t SIZE>
void PrintArr(const T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++)
        std::cout << arr[i] << " | ";

    std::cout << std::endl;
}

template <typename T, const size_t SIZE>
void FillArr(T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++)
        arr[i] = rand() % (MAX_RAND - MIN_RAND + 1) + MIN_RAND;
    PrintArr(arr);
}

template <typename T, const size_t SIZE, const size_t SUB_SIZE>
void SplitArray(const T (&initial_array)[SIZE], T (&sub_array_1)[SUB_SIZE], T (&sub_array_2)[SUB_SIZE]) {
    if (SUB_SIZE * 2 > SIZE) {
        std::cerr << "Sub array size is too large\n";
        return;
    }
    for (size_t i = 0; i < SUB_SIZE ; i++)
        sub_array_1[i] = initial_array[i];
    for (size_t i = SUB_SIZE, j = 0; i < SIZE ; i++, j++)
        sub_array_2[j] = initial_array[i];

    std::cout << "Initial was split into to sub arrays: \n";
    PrintArr(sub_array_1);
    PrintArr(sub_array_2);
}


template <typename T, const size_t SIZE>
void ConcatenateArraysSum(const T (&initial_array_1)[SIZE], T (&initial_array_2)[SIZE], T (&concatenated_array)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++)
        concatenated_array[i] = initial_array_1[i] + initial_array_2[i];

    std::cout << "Concatanated array with elements sum:\n";
    PrintArr(concatenated_array);
}



void RecalculateArray(int*& big_expenses_list, int big_expenses_count) {
    int* temp = new int[big_expenses_count];

    if (big_expenses_list != nullptr) {
        for (size_t i = 0; i < big_expenses_count - 1; i++) {
            temp[i] = big_expenses_list[i];
        }
        delete[] big_expenses_list;
    }

    big_expenses_list = temp;
}

template <typename T, const int SIZE>
void PrintBigExpenses(const T (&expenses_list)[SIZE], const int* big_expenses_indices, const int big_expenses_count) {
    const char* weekdays[] = {"Monday", "Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};

    for (size_t i = 0; i < big_expenses_count; i++) {
        int day_index = big_expenses_indices[i];
        if (day_index >= 0 && day_index < SIZE && day_index < 7) {
            std::cout << weekdays[day_index] << " = " << expenses_list[day_index] << std::endl;
        }
    }
}

template <typename T, const int SIZE>
void CalculateExpenses(const T (&expenses_list)[SIZE]) {
    int expenses_sum = 0;
    int average_expenses = 0;
    int big_expenses_count = 0;
    int* big_expenses_list = nullptr;
    for (size_t i = 0; i < SIZE; i++) {
        expenses_sum += expenses_list[i];
        if (expenses_list[i] > 100) {
            big_expenses_count++;
            RecalculateArray(big_expenses_list, big_expenses_count);
            big_expenses_list[big_expenses_count - 1] = i;
        }
    }
    average_expenses = expenses_sum / SIZE;
    std::cout << "Average expenses is: " << average_expenses
    << "\nSum of all expenses: " << expenses_sum << std::endl;
    PrintBigExpenses(expenses_list, big_expenses_list, big_expenses_count);

    delete[] big_expenses_list;
}

struct Apartment {
    int resident_amount = 0;
    int apartment_number = 0;
    int entrance_number = 0;
    int floor_number = 0;
};
const int ENTRANCES = 4;
const int FLOORS = 5;
const int APARTMENTS_PER_FLOOR = 2;
const int TOTAL_APARTMENTS = ENTRANCES * FLOORS * APARTMENTS_PER_FLOOR;

 Apartment apartments_list[ENTRANCES][FLOORS][APARTMENTS_PER_FLOOR] = {
    {
        {{3}, {2}},
        {{4}, {5}},
        {{1}, {6}},
        {{2}, {4}},
        {{3}, {7}}
    },
    {
            {{2}, {3}},
            {{5}, {1}},
            {{4}, {2}},
            {{6}, {3}},
            {{2}, {4}}
    },
    {
            {{1}, {8}},
            {{3}, {2}},
            {{4}, {5}},
            {{2}, {1}},
            {{6}, {3}}
    },
    {
            {{4}, {2}},
            {{3}, {7}},
            {{1}, {3}},
            {{5}, {2}},
            {{4}, {6}}
    }
};

template <const int ENTRANCES, const int FLOORS, const int APARTMENTS_PER_FLOOR>
void SetApartmentsInfo(Apartment (&apartments_list)[ENTRANCES][FLOORS][APARTMENTS_PER_FLOOR]) {
    int apartment_number = 1;
    for (size_t entrance = 0; entrance < ENTRANCES; entrance++) {
        for (size_t floor = 0; floor < FLOORS; floor++) {
            for (size_t apartment = 0; apartment < APARTMENTS_PER_FLOOR; apartment++) {
                apartments_list[entrance][floor][apartment].apartment_number = apartment_number++;
                apartments_list[entrance][floor][apartment].floor_number = floor;
                apartments_list[entrance][floor][apartment].entrance_number = entrance;

            }
        }
    }
}

void GetApartmentResidents(int apartment_number) {
    if (apartment_number < 1 || apartment_number > TOTAL_APARTMENTS) {
        std::cerr << "Invalid apartment number\n";
        return;
    }
    for (size_t entrance = 0; entrance < ENTRANCES; entrance++) {
        for (size_t floor = 0; floor < FLOORS; floor++) {
            for (size_t apartment = 0; apartment < APARTMENTS_PER_FLOOR; apartment++) {
                Apartment &target_apartment = apartments_list[entrance][floor][apartment];
                if (target_apartment.apartment_number == apartment_number) {
                    std::cout << "Apartment #" << apartment_number
                              << " has " << target_apartment.resident_amount << " residents.\n";

                    if (apartment > 0) {
                        Apartment &neighbour_left = apartments_list[entrance][floor][apartment - 1];
                        std::cout << "Neighbour (Apartment #" << neighbour_left.apartment_number
                                  << ") has " << neighbour_left.resident_amount << " residents.\n";
                    }
                    if (apartment < APARTMENTS_PER_FLOOR - 1) {
                        Apartment &neighbour_right = apartments_list[entrance][floor][apartment + 1];
                        std::cout << "Neighbour (Apartment #" << neighbour_right.apartment_number
                                  << ") has " << neighbour_right.resident_amount << " residents.\n";
                    }
                    return;
                }
            }
        }
    }
}
void GetResidentPerEntrance(int entrance_number) {
    int total_resident_amount = 0;
    if (entrance_number < 0 || entrance_number > TOTAL_APARTMENTS) {
        std::cerr << "Invalid entrance number\n";
        return;
    }
    for (size_t floor = 0; floor < FLOORS; floor++) {
        for (size_t apartment = 0; apartment < APARTMENTS_PER_FLOOR; apartment++)
             total_resident_amount += apartments_list[entrance_number][floor][apartment].resident_amount;
    }
    std::cout << "Total resident amount in entrance [" << entrance_number << "] = " << total_resident_amount << std::endl;
}

void RecalculateResidents(int*& big_family_residents, int bif_families_count) {
    int* temp = new int[bif_families_count];

    if (big_family_residents != nullptr) {
        for (size_t i = 0; i < bif_families_count - 1; i++) {
            temp[i] = big_family_residents[i];
        }
        delete[] big_family_residents;
    }

    big_family_residents = temp;
}
void FindBigFamilies() {
    int big_families_count = 0;
    int* big_family_residents = nullptr;
    for (size_t entrance = 0; entrance < ENTRANCES; entrance++) {
        for (size_t floor = 0; floor < FLOORS; floor++) {
            for (size_t apartment = 0; apartment < APARTMENTS_PER_FLOOR; apartment++) {
               if (apartments_list[entrance][floor][apartment].resident_amount >= 5) {
                   big_families_count++;
                   RecalculateResidents(big_family_residents, big_families_count);
                   big_family_residents[big_families_count - 1] = apartments_list[entrance][floor][apartment].apartment_number;
               }
            }
        }
    }
    std::cout << "Apartments with big families: \n";
    for (int i = 0; i < big_families_count; i++)
        std::cout << "[" << big_family_residents[i] << "] ";

    delete[] big_family_residents;
}


template <typename T, const int SIZE>
void CalculateAvgTemp(const T (&january_temperatures)[SIZE]) {
    int temps_sum = 0;
    int avg_temp = 0;
    for (size_t i = 0; i < SIZE; i++) temps_sum += january_temperatures[i];
    avg_temp = temps_sum / SIZE;
    std::cout << "Average temperature: " << avg_temp << std::endl;
}

template <typename T, const int SIZE>
void FindBelowPoint(const T (&january_temperatures)[SIZE], int min_temp_point) {
    int event_frequency = 0;
    for (size_t i = 0; i < SIZE; i++) {
        if (january_temperatures[i] < min_temp_point) event_frequency++;
    }
    std::cout << "Frequency of temperature drops: " << event_frequency << std::endl;
}

int GenerateNumber() {
    return rand() % (999999 - 100000 + 1) + 100000;
}

struct CarModel {
    char* model = nullptr;
    int number = 0;
    int price;
    CarModel(const char* model, int price) {
        this->model = new char[strlen(model) + 1];
        strcpy(this->model, model);
        this->number = GenerateNumber();
        this->price = price;
    }
    CarModel(const CarModel& other) {
        model = new char[strlen(other.model) + 1];
        strcpy(model, other.model);
        number = other.number;
        price = other.price;
    }
    ~CarModel() { delete[] model; }
};

template <const int SIZE>
void PrintCarsList(CarModel (&cars_list)[SIZE]) {
    for (int i = 0; i < SIZE; i++)
        std::cout << cars_list[i].model << " | " << cars_list[i].number << " | " << cars_list[i].price << std::endl;
}

template <const int SIZE>
void FindMostExpensive( CarModel (&cars_list)[SIZE]) {
    int max_price = cars_list[0].price;
    int max_price_occurences = 0;
    int first_max_index = 0;
    int last_max_index = 0;
    for (int i = 1; i < SIZE; i++) {
        if (cars_list[i].price > max_price) {
            max_price = cars_list[i].price;
            max_price_occurences = 1;
            first_max_index = i;
            last_max_index = i;
        }
        else if (cars_list[i].price == max_price) {
            max_price_occurences++;
            last_max_index = i;
        }
    }
    if (max_price_occurences == 1) {
        std::cout << "Most expensive car:\n"
        << cars_list[first_max_index].model << " | " << cars_list[first_max_index].number << " | " << cars_list[first_max_index].price << std::endl;
    }
    else {
        std::cout << "First most expensive car:\n"
        << cars_list[first_max_index].model << " | " << cars_list[first_max_index].number << " | " << cars_list[first_max_index].price << std::endl;
        std::cout << "Last most expensive car:\n"
        << cars_list[last_max_index].model << " | " << cars_list[last_max_index].number << " | " << cars_list[last_max_index].price << std::endl;
    }

}
int main() {
    srand(time(nullptr));
    // Написать программу, копирующую последовательно элементы
    // одного массива размером 10 элементов в 2 массива размером
    // 5 элементов каждый. Элементы первоначального массива можно
    // сгенерировать в произвольном диапазоне.

    // const size_t SIZE = 10;
    // const size_t SUB_SIZE = 5;
    // int initial_array[SIZE];
    // FillArr(initial_array);
    // int sub_array_1[SUB_SIZE] = {0}, sub_array_2[SUB_SIZE] = {0};
    // PrintArr(sub_array_1);
    // PrintArr(sub_array_2);
    //
    // SplitArray(initial_array, sub_array_1, sub_array_2);

    //  Напишите программу, которая выполняет поэлементную
    //  сумму двух массивов и результат заносит в третий массив.
    //  Элементы массивов можно сгенерировать в произвольном
    //  диапазоне.
    // const size_t SIZE = 10;
    // int initial_array_1[SIZE], initial_array_2[SIZE];
    // FillArr(initial_array_1);
    // FillArr(initial_array_2);
    //
    // int concatenated_array[SIZE];
    // ConcatanateArraysSum(initial_array_1, initial_array_2, concatenated_array);


    // Пользователь вводит данные о своих расходах в долларах за неделю (каждый день). Написать программу, которая
    // вычисляет:
    // среднюю (за неделю) потраченную сумму;
    // общую сумму, потраченную пользователем за неделю;
    //  количество дней и их названия (например, «вторник»), когда сумма расхода (в день) превысила 100 долларов.

    // const int EXPENSES_AMOUNT = 7;
    // // для простоты тесторивания сделал сразу готовый массив с затратами
    // int expenses_list[EXPENSES_AMOUNT] = {105, 243, 78, 45, 34, 55, 103};
    // CalculateExpenses(expenses_list);


    // Известны данные курса валют (курс доллара по отношению
    // к евро) за все месяцы года и начисленные проценты за каж-
    // дый месяц на депозитном счету в евро. Все данные вводятся
    // пользователем, в том числе и сумма на депозите в евро.
    // Написать программу, которая по запросу пользователя
    // (номер месяца) выводит в консоль размер допустимой суммы,
    // которую он может обналичить, при условии, что у него долла-
    // ровая карта, обналичить можно не более 50% от начисленной
    // суммы в том случае, если начисленная сумма в этот месяц
    // составляет не менее 500$


    //  В массиве хранится информация о количестве жильцов
    // каждой квартиры пятиэтажного дома (4 подъезда, на
    // каждом этаже по 2 квартиры).
    // а) по выбранному номеру квартиры определить ко-
    // личество жильцов, а также их соседей проживающих
    // на одном этаже,
    // 6) определить суммарное количество жильцов для
    // каждого подъезда;
    //     в) определить номера квартир, где живут многодетные
    //     семьи. Условно будем считать таковыми, у которых
    //     количество членов семьи превышает пять человек.
    // SetApartmentsInfo(apartments_list);
    // GetApartmentResidents(4);
    // GetResidentPerEntrance(0);
    // FindBigFamilies();

    // Дана температура воздуха за каждый день января. Определить:
    // среднюю температуру за месяц;
    // сколько раз температура воздуха опускалась нижеуказанной метки.
    // int january_temperatures[31] = {
    //     -2, -3, -1, 0,  1,
    //     -4, -5, -3, -2, -1,
    //      0,  1,  2,  0, -2,
    //     -1, -3, -4, -2,  1,
    //      2,  3,  1,  0, -1,
    //     -2, -3, -1,  2,  3,
    //      1
    // };
    // CalculateAvgTemp(january_temperatures);
    // FindBelowPoint(january_temperatures, 0);

    // В массиве хранится информация о стоимости 10 марок автомобилей.
    // Определить сумму наиболее дорогого автомобиля и узнать его номер.
    // Если таких автомобилей несколько, определить:
    // номер первого такого автомобиля;
    // номер последнего такого автомобиля.
    CarModel cars_list[] = {
        CarModel("Toyota Camry", 25000),
        CarModel("Honda Civic", 22000),
        CarModel("Ford Mustang", 35000),
        CarModel("BMW X5", 50000),
        CarModel("BMW X5", 55000),
        CarModel("Audi A4", 40000),
        CarModel("Volkswagen Golf", 23000),
        CarModel("Nissan Altima", 24000),
        CarModel("Mercedes S-Class", 55000),
        CarModel("Toyota Camry", 25000),
    };
    PrintCarsList(cars_list);
    FindMostExpensive(cars_list);


    return 0;
}