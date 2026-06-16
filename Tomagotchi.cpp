#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

struct Pet {
    string name;
    int HP;
    int hunger;
    int energy;
    int happiness;

    void TomagotchiStatistic() {
        cout << "Name: " << name << endl;
        cout << "HP: " << HP << endl;
        cout << "Hunger: " << hunger << endl;
        cout << "Happiness: " << happiness << endl;
        cout << "Energy: " << energy << endl;
    }
};

void Matrix(char matrix[][35], int Xsize, int Ysize);
void PrintMatrix(char matrix[][35], int Xsize, int Ysize);
void Tomagothci(char matrix[][35]);
void dream(Pet& tom);
void TV(Pet& tom, char matrix[][35]);

int main() {
    srand(time(NULL));
    const int Xsize = 10;
    const int Ysize = 35;
    Pet tomagotchi;

    tomagotchi.name = "Tochma";
    tomagotchi.HP = 100;
    tomagotchi.hunger = 100;
    tomagotchi.happiness = 100;
    tomagotchi.energy = 100;

    char matrix[Xsize][Ysize];

    int hungCounter = 0;
    int timeCounter = 0;

    bool isEating = false;
    int eatingTimer = 0;

    bool isSleep = false;


    while (tomagotchi.HP > 0) {

        if (_kbhit()) {
            char key = _getch();

            if (key == '0')
                break;

            // действия 

            if (key == 'f' || key == 'F') {
                tomagotchi.hunger += 20;
                if (tomagotchi.hunger > 100) tomagotchi.hunger = 100;

                isEating = true;
                eatingTimer = 0;
            }
            else if (key == 'e' || key == 'E') {
                tomagotchi.energy += 30;
                if (tomagotchi.energy > 100) tomagotchi.energy = 100;

                isSleep = true;
            }

            else if (key == 'w' || key == 'W') {
                TV(tomagotchi, matrix);
            }
        }


        if (isEating) {
            eatingTimer++;
            if (eatingTimer >= 15) { 
                isEating = false;
                eatingTimer = 0;
            }
        }

        timeCounter++;

        if (timeCounter >= 70) {
            tomagotchi.hunger -= 5;
            tomagotchi.energy -= 2;

            if (tomagotchi.energy < 30) {
                tomagotchi.happiness -= 8;
            }
            else if (tomagotchi.energy < 60) {
                tomagotchi.happiness -= 3;
            }

            if (tomagotchi.hunger < 0) tomagotchi.hunger = 0;
            if (tomagotchi.energy < 0) tomagotchi.energy = 0;
            if (tomagotchi.happiness < 0) tomagotchi.happiness = 0;

            timeCounter = 0;
        }

        if (tomagotchi.hunger == 0) {
            hungCounter++;
            if (hungCounter >= 50) {
                tomagotchi.HP -= 10;
                hungCounter = 0;
            }
        }
        else {
            hungCounter = 0;
        }

        // рендер матрици
        system("cls");
        Matrix(matrix, Xsize, Ysize);
        Tomagothci(matrix);

        // настроение

        if (tomagotchi.happiness > 70) {
            matrix[3][14] = '^'; // Веселый :)
            matrix[3][16] = '^';
            
        }
        else if (tomagotchi.happiness > 41) {
            matrix[3][14] = 'o'; // нейтральный :|
            matrix[3][16] = 'o';
        }
        else {
            matrix[3][14] = '-'; // грустный :(
            matrix[3][16] = '-';
        }
        // эмоции

        if (isEating) {
            matrix[3][15] = 'O';
        }

        if (isSleep) {
            matrix[2][15] = 'z';
            matrix[1][16] = 'Z';
            matrix[1][17] = 'Z';
            matrix[3][14] = '-';
            matrix[3][15] = '_';
            matrix[3][16] = '-';
        }

        PrintMatrix(matrix, Xsize, Ysize);
        tomagotchi.TomagotchiStatistic();


        if (isSleep) {
            dream(tomagotchi);
            isSleep = false;
            continue;
        }

        cout << "\n[F] - Feed | [E] - Sleep | [W] - TV" << endl;

        Sleep(20);
    }

    // экрна проигрыша 
    if (tomagotchi.HP <= 0) {
        system("cls");
        Matrix(matrix, Xsize, Ysize);
        PrintMatrix(matrix, Xsize, Ysize);
        tomagotchi.TomagotchiStatistic();
        cout << "\n" << tomagotchi.name << " was given into good hands." << endl;
    }
}

void Matrix(char matrix[][35], int Xsize, int Ysize) {
    for (int i = 0; i < Xsize; i++) {
        for (int j = 0; j < Ysize; j++) {
            if (i == 0 || i == Xsize - 1 || j == 0 || j == Ysize - 1)
                matrix[i][j] = '|';
            else
                matrix[i][j] = ' ';
        }
    }
}

void PrintMatrix(char matrix[][35], int Xsize, int Ysize) {
    for (int i = 0; i < Xsize; i++) {
        
        for (int j = 0; j < Ysize; j++) {
            cout << matrix[i][j];
        }
        cout << endl;
    }
}

void Tomagothci(char matrix[][35]) {
    matrix[2][13] = '/';
    matrix[2][14] = '\\';
    matrix[2][15] = '_';
    matrix[2][16] = '/';
    matrix[2][17] = '\\';
    
    matrix[3][12] = '(';
    matrix[3][14] = '^';
    matrix[3][15] = '.';
    matrix[3][16] = '^';
    matrix[3][17] = ' ';
    matrix[3][18] = ')';

    matrix[4][12] = '<';
    matrix[4][13] = '_';
    matrix[4][14] = '_';
    matrix[4][15] = '_';
    matrix[4][16] = '_';
    matrix[4][17] = '_';
    matrix[4][18] = '>';

    matrix[5][12] = '/';
    matrix[5][13] = '_';
    matrix[5][14] = '/';
    matrix[5][16] = '\\';
    matrix[5][17] = '_';
    matrix[5][18] = '\\';
}

void dream(Pet& tom) {
    int chance = rand() % 10;

    if (chance == 5) {
        tom.happiness -= 10;
        if (tom.happiness < 0) tom.happiness = 0;
        cout << '\n' << tom.name << " had a nightmare... :(" << endl;
        Sleep(2000);
    }
    else if (chance == 7) {
        tom.happiness += 25;
        if (tom.happiness > 100) tom.happiness = 100;
        cout << '\n' << tom.name << " had a good dream! :)" << endl;
        Sleep(2000);
    }
    else {
        cout << '\n' << tom.name << " slept well" << endl;
        Sleep(1500);
    }
}

void TV(Pet& tom, char matrix[][35]) {
    int chance = rand() % 3;
    tom.energy -= 10;
    if (tom.energy < 0) tom.energy = 0;

    for (int i = 2; i <= 6; i++) {
        for (int j = 24; j <= 32; j++) {
            if (i == 2 || i == 6 || j == 24 || j == 32)
                matrix[i][j] = '#';
        }
    }
    matrix[7][26] = '/';
    matrix[7][30] = '\\';

    if (chance == 0) {
        tom.happiness += 15;
        if (tom.happiness > 100) tom.happiness = 100;


        matrix[4][27] = ')'; matrix[4][28] = ':'; matrix[4][29] = ')';

        system("cls");
        PrintMatrix(matrix, 10, 35);
        tom.TomagotchiStatistic();
        cout << "\n " << tom.name << " is watching cartoons! (+Happiness)" << endl;
    }
    else if (chance == 1) {
        tom.happiness -= 10;
        if (tom.happiness < 0) tom.happiness = 0;

        matrix[4][26] = ' '; matrix[4][27] = 'B'; matrix[4][28] = 'O'; matrix[4][29] = 'O'; matrix[4][30] = '!';

        system("cls");
        PrintMatrix(matrix, 10, 35);
        tom.TomagotchiStatistic();
        cout << "\n " << tom.name << " watched scary news... (-Happiness)" << endl;
    }

    else {
        matrix[4][27] = '-'; matrix[4][28] = '_'; matrix[4][29] = '-';

        system("cls");
        PrintMatrix(matrix, 10, 35);
        tom.TomagotchiStatistic();
        cout << "\n " << tom.name << " is bored by the TV show" << endl;
    }

    Sleep(3000);
}