#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>
using namespace std;


struct Owner
{
    char fam[40];
    char name[40];
    char otch[40];
    char car[16];
    char phone[16];
    char pass[16];
};


Owner createOwner()
{
    Owner ow;

    cout << "Фамилия: ";
    cin.getline(ow.fam, 40);

    cout << "Имя: ";
    cin.getline(ow.name, 40);

    cout << "Отчество: ";
    cin.getline(ow.otch, 40);

    cout << "Номер авто: ";
    cin.getline(ow.car, 16);

    cout << "Телефон: ";
    cin.getline(ow.phone, 16);

    cout << "Техпаспорт: ";
    cin.getline(ow.pass, 16);

    return ow;
}


void formFile(const char* filename, int count)
{
    FILE* f = fopen(filename, "wb");
    if(f == NULL)
    {
        perror("Ошибка открытия файла для записи");
        exit(1);
    }

    for(int i{0}; i < count; i++)
    {
        cout << "\n--- Владелец " << (i + 1) << " ---" << endl;
        Owner ow = createOwner();
        if(fwrite(&ow, sizeof(Owner), 1, f) != 1)
        {
            perror("Ошибка записи в файл");
            fclose(f);
            exit(2);
        }
    }
    fclose(f);
}


void printFile(const char* filename)
{
    FILE* f = fopen(filename, "rb");
    if(f == NULL)
    {
        perror("Ошибка открытия файла для чтения");
        exit(3);
    }

    Owner ow;
    int index{1};
    cout << "\nСодержимое файла:" << endl;
    while(fread(&ow, sizeof(Owner), 1, f) == 1)
    {
        cout << index << ". " << ow.fam
             << " " << ow.name
             << " " << ow.otch
             << " | Авто: " << ow.car
             << " | Телефон: " << ow.phone
             << " | Техпаспорт: " << ow.pass << endl;
        index++;
    }
    fclose(f);
}


bool isFamEqual(Owner ow, const char* fam)
{
    return (strcmp(ow.fam, fam) == 0);
}


// Удаление владельца по номеру записи
void deleteByNumber(const char* filename, int targetNum)
{
    FILE* f = fopen(filename, "rb");
    FILE* temp = fopen("temp.dat", "wb");
    if((f == NULL) || (temp == NULL))
    {
        perror("Ошибка открытия файлов при удалении");
        exit(4);
    }

    Owner ow;
    int currentNum{1};
    int deletedCount{0};

    while(fread(&ow, sizeof(Owner), 1, f) == 1)
    {
        if(currentNum == targetNum)
        {
            deletedCount++;
            currentNum++;
            continue;
        }

        if(fwrite(&ow, sizeof(Owner), 1, temp) != 1)
        {
            perror("Ошибка записи во временный файл");
            fclose(f);
            fclose(temp);
            exit(5);
        }
        currentNum++;
    }

    fclose(f);
    fclose(temp);

    if(deletedCount == 0)
    {
        cout << "Запись с номером " << targetNum << " не найдена." << endl;
    }

    remove(filename);
    rename("temp.dat", filename);
}


// Вставка двух новых владельцев перед владельцем с заданной фамилией
void insertBeforeFam(const char* filename, const char* fam)
{
    FILE* f = fopen(filename, "rb");
    FILE* temp = fopen("temp.dat", "wb");
    if((f == NULL) || (temp == NULL))
    {
        perror("Ошибка открытия файлов при добавлении");
        exit(6);
    }

    Owner ow;
    bool inserted = false;

    while(fread(&ow, sizeof(Owner), 1, f) == 1)
    {
        if(!inserted && isFamEqual(ow, fam))
        {
            cout << "\nВведите первого нового владельца:" << endl;
            Owner first = createOwner();
            fwrite(&first, sizeof(Owner), 1, temp);

            cout << "\nВведите второго нового владельца:" << endl;
            Owner second = createOwner();
            fwrite(&second, sizeof(Owner), 1, temp);

            inserted = true;
        }

        if(fwrite(&ow, sizeof(Owner), 1, temp) != 1)
        {
            perror("Ошибка записи во временный файл");
            fclose(f);
            fclose(temp);
            exit(7);
        }
    }

    fclose(f);
    fclose(temp);

    if(!inserted)
    {
        cout << "Владелец с фамилией " << fam << " не найден." << endl;
    }

    remove(filename);
    rename("temp.dat", filename);
}


int main()
{
    setlocale(LC_ALL, "Russian");

    const char* filename = "owners.dat";
    int n;

    cout << "Количество записей (не менее 5): ";
    cin >> n;
    cin.ignore();

    formFile(filename, n);
    printFile(filename);

    int targetNum;
    cout << "\nНомер записи для удаления: ";
    cin >> targetNum;
    cin.ignore();

    deleteByNumber(filename, targetNum);
    printFile(filename);

    char fam[40];
    cout << "\nФамилия, перед которой добавить двух владельцев: ";
    cin.getline(fam, 40);

    insertBeforeFam(filename, fam);
    printFile(filename);

    return 0;
}