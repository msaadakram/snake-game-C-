#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstring>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>
using namespace std;
int const w = 17;
int const h = 32;
string player;
int x, y;
int fx, fy;
int s, tail;
int stx[100], sty[100];
int score;
int d, mode;
int mod;
bool runsolid;
enum direction
{
    STOP,
    LEFT,
    RIGHT,
    UP,
    DOWN
} m;
bool gameover, pr;

void setup()
{
    srand(time(0));
    pr = true;
    score = 0;
    m = STOP;
    gameover = true;
    x = w / 2;
    y = h / 2;
    tail = 0;
label1:
    fx = rand() % w;
    if (fx == 0 || fx == 1 || fx == 1 || fx == (w - 1) || fx == (h - 2) || fx == 0 || fx == (w - 2) || fx == (h - 1))
        goto label1;
label2:
    fy = rand() % h;
    if (fy == 0 || fy == 1 || fy == 1 || fy == (w - 1) || fy == (h - 2) || fy == 0 || fy == (w - 2) || fy == (h - 1))
        goto label2;
}

void boundary()
{
    if (gameover)
    {
        if (pr)
        {
            system("cls");
            for (int i = 0; i < w; i++)
            {
                for (int j = 0; j < h; j++)
                {
                    if (i == 0 || i == 1 || j == 1 || i == (w - 1) || j == (h - 2) || j == 0 || i == (w - 2) || j == (h - 1))
                    {
                        cout << "$";
                    }

                    else if (i == x && j == y)
                    {
                        cout << "O";
                    }
                    else if (fx == i && fy == j)
                    {
                        cout << "+";
                    }
                    else
                    {
                        s = 7;
                        if (s == 7)
                        {
                            for (int a = 0; a <= tail; a++)
                            {
                                if (stx[a] == i && sty[a] == j)
                                {
                                    cout << "o";
                                    s = 8;
                                }
                            }
                        }
                        if (s == 7)
                            cout << " ";
                    }
                }
                cout << endl;
            }
            cout << "      SCORE OF " << player << " SNAKE:" << endl
                 << "\t      $" << score << "$" << endl;
        }
    }
}

void move()
{
    if (kbhit())
    {
        switch (getch())
        {
        case '2':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                if (m != DOWN)
                    m = UP;
            }
            break;
        case '8':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                if (m != UP)
                    m = DOWN;
            }
            break;
        case '4':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                if (m != RIGHT)
                    m = LEFT;
            }
            break;
        case '6':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                if (m != LEFT)
                    m = RIGHT;
            }
            break;
        case '0':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                gameover = false;
            }
            break;
        case '5':
            if (!((x <= 1) || (x >= (w - 2)) || (y <= 1) || (y >= (h - 2))))
            {
                pr = !pr;
            }
        }
    }
}

void axis()
{
    if (pr)
    {
        switch (m)
        {
        case UP:

            x--;
            break;
        case DOWN:

            x++;
            break;
        case LEFT:

            y--;
            break;
        case RIGHT:

            y++;
            break;
        }
    }
}

void collision()
{
    if (pr)
    {
        if (runsolid)
        {
            if (x == 0 || x == 1 || y == 1 || x == (w - 1) || y == (h - 2) || y == 0 || x == (w - 2) || y == (h - 1))
            {
                gameover = false;
            }
        }
        if (!runsolid)
        {
            if (x <= 1)
            {
                x = (w - 3);
            }
            else if (x >= (w - 2))
            {
                x = 2;
            }
            else if (y <= 1)
            {
                y = (h - 3);
            }
            else if (y >= (h - 2))
            {
                y = 2;
            }
        }
        for (int b = 0; b <= tail; b++)
        {
            if (stx[b] == x && sty[b] == y)
            {
                gameover = false;
            }
        }
    }
}
void fruit()
{
    if (pr)
    {
        for (int a = 0; a <= tail; a++)
        {
            if (stx[a] != x && sty[a] != y)
            {
                if (x == fx && fy == y)
                {
                    tail++;
                    score += 10;
                label1:
                    fx = rand() % w;
                    if (fx == 0 || fx == 1 || fx == 1 || fx == (w - 1) || fx == (h - 2) || fx == 0 || fx == (w - 2) || fx == (h - 1))
                        goto label1;
                label2:
                    fy = rand() % h;
                    if (fy == 0 || fy == 1 || fy == 1 || fy == (w - 1) || fy == (h - 2) || fy == 0 || fy == (w - 2) || fy == (h - 1))
                        goto label2;
                }
            }
        }
    }
}
void logic()
{
    if (pr)
    {
        int perx, pery, perx2, pery2;
        perx = stx[0];
        pery = sty[0];
        perx = x;
        pery = y;
        for (int b = 1; b <= tail; b++)
        {
            perx2 = stx[b];
            pery2 = sty[b];
            stx[b] = perx;
            sty[b] = pery;
            perx = perx2;
            pery = pery2;
        }
    }
}
void playername()
{
    cout << "\t ENTER YOUR NAME:\n\t      ";
    cin >> player;
    cout << "________________________________________________________________\n";
}
int difficulty()
{
    cout << "SELECT YOUR DIFFICULTY LEVEL:";
    cout << endl
         << "1:EASY\n2:MEDIUM\n3:HARD";
    cout << endl
         << "NOTE:\nif you can not select any mode. So, i can select default medium mode.It's OK!\n\t\t";
    cin >> mode;
    switch (mode)
    {
    case 1:
        d = 500;
        break;
    case 2:
        d = 250;
        break;
    case 3:
        d = 150;
        break;
    default:
        d = 150;
    }
    return d;
}
void modeable()
{
    cout << "________________________________________________________________\n";
    cout << "SELECT YOUR MODE OF GAME:";
    cout << endl;
    cout << "1:SOLID WALL";
    cout << endl;
    cout << "2:VIRTUAL WALL";
    cout << endl
         << "\t\t";
    cin >> mod;
    switch (mod)
    {
    case 1:
        runsolid = true;
        break;
    case 2:
        runsolid = false;
        break;
    default:
        runsolid = false;
    }
}
int main()
{
    setup();
    playername();
    difficulty();
    modeable();

    while (gameover)
    {
        move();
        axis();
        collision();
        boundary();
        logic();
        fruit();
        this_thread::sleep_for(chrono::milliseconds(d));
    }
    return 0;
}