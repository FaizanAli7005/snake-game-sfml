#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

// settings of game window
const int width = 50;
const int height = 20;
const int pix_sz = 20;
// snake settings
int snakeX[100], snakeY[100];
int snakelen;
int fruitX, fruitY;
int dir;
bool gameend;
bool walls[width][height];
int customscr = 0;
int endlesscr = 0;
int lvlscr = 0;
int curendlesscr = 0;
int curlvlscr = 0;
int curcustomscr = 0;
// speed hiererchy for levels
const float endlesspd = 0.15f;
const float lvl1spd = 0.17f;
const float lvl2spd = 0.14f;
const float lvl3spd = 0.12f;
int spd = 100;
sf::Color snakecolor = sf::Color::Green;
// declaration of all functions
void spawnfruit()
{do
        {fruitX = rand() % width;
        fruitY = rand() % height;} while (walls[fruitX][fruitY]);
}

void reset()
{
    snakelen = 1;
    snakeX[0] = width / 2;
    snakeY[0] = height / 2;
    dir = 2;
    curendlesscr = 0;
    curlvlscr = 0;
    curcustomscr = 0;
    gameend = false;
    spawnfruit();
// clearance of all walls
    for (int x = 0; x < width; x++)
        {for (int y = 0; y < height; y++)
            {walls[x][y] = false;}}
}

void initlvl(int level)
{
    for (int x = 0; x < width; x++)
        {for (int y = 0; y < height; y++)
            {walls[x][y] = false;}}

    // wall selection based on level
    if (level == 1)
        {for (int i = 10; i < 20; i++)
            {walls[i][10] = true;}}
    else if (level == 2)
        {for (int i = 5; i < 15; i++)
            {walls[i][5] = true;
            walls[i][15] = true;}}
    else if (level == 3)
        {for (int i = 0; i < width; i++)
            {if (i % 2 == 0)
                {walls[i][8] = true;
                walls[i][12] = true;}}}
}

void upd(bool chkwalls)
{
    // updating snake body's position
    for (int i = snakelen - 1; i > 0; i--)
        {snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];}

    // updating snake's head as per direction
    if (dir == 1) snakeY[0]--;
    else if (dir == 2) snakeX[0]++;
    else if (dir == 3) snakeY[0]++;
    else if (dir == 4) snakeX[0]--;

    // check collisions based on mode
    if (chkwalls)
        {if (snakeX[0] < 0 || snakeX[0] >= width ||
            snakeY[0] < 0 || snakeY[0] >= height ||
            walls[snakeX[0]][snakeY[0]])
            {gameend = true;
            return;}}
    else
        {// to make snake appear from another side in endless
        if (snakeX[0] < 0) snakeX[0] = width - 1;
        if (snakeX[0] >= width) snakeX[0] = 0;
        if (snakeY[0] < 0) snakeY[0] = height - 1;
        if (snakeY[0] >= height) snakeY[0] = 0;}

    // to check collisions with own body
    for (int i = 1; i < snakelen; i++)
        {if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
            {gameend = true;
            return;}}

    // fruit eating mechanism
    if (snakeX[0] == fruitX && snakeY[0] == fruitY)
        {snakelen++;
        if (chkwalls)
            {curcustomscr += 10;
            curlvlscr += 10;}
        else
            {curendlesscr += 10;}
        spawnfruit();}
}

void render(sf::RenderWindow &window)
{
    // BG COLOR
    window.clear(sf::Color(144, 238, 144));

    // drawing the fruit
    sf::RectangleShape fruit(sf::Vector2f(pix_sz - 2, pix_sz - 2));
    fruit.setFillColor(sf::Color::Red);
    fruit.setPosition(fruitX * pix_sz, fruitY * pix_sz);
    window.draw(fruit);

    // drawing the snake
    sf::RectangleShape snake(sf::Vector2f(pix_sz - 2, pix_sz - 2));
    snake.setFillColor(snakecolor);
    for (int i = 0; i < snakelen; i++)
        {snake.setPosition(snakeX[i] * pix_sz, snakeY[i] * pix_sz);
        window.draw(snake);}

    // drawing walls
    sf::RectangleShape wall(sf::Vector2f(pix_sz - 2, pix_sz - 2));
    wall.setFillColor(sf::Color::Blue);
    for (int x = 0; x < width; x++)
        {for (int y = 0; y < height; y++)
            {if (walls[x][y])
                {wall.setPosition(x * pix_sz, y * pix_sz);
                window.draw(wall);}}}

    window.display();
}

void savescr()
{
    ofstream file("highscores.txt");
    if (file.is_open())
        {file << endlesscr << endl << lvlscr << endl << customscr << endl;
        file.close();}
}

void loadscr()
{
    ifstream file("highscores.txt");
    if (file.is_open())
        {file >> endlesscr >> lvlscr >> customscr;
        file.close();}
}

void savegmstate()
{
    ofstream file("savegame.txt");
    if (file.is_open())
        {file << snakelen << endl;
        // saving snake's current pos
        for (int i = 0; i < snakelen; i++)
            {file << snakeX[i] << " " << snakeY[i] << endl;}
        // saving game;s current state
        file << fruitX << " " << fruitY << endl << curendlesscr << endl << curlvlscr << endl << dir << endl << gameend << endl;
        file.close();}
}

void loadgmstate()
{
    ifstream file("savegame.txt");
    if (file.is_open())
        {file >> snakelen;
        // loading snake pos
        for (int i = 0; i < snakelen; i++)
            {file >> snakeX[i] >> snakeY[i];}
        // loading game state
        file >> fruitX >> fruitY >> curendlesscr >> curlvlscr >> dir >> gameend;
        file.close();}
}

bool chktorestore()
{
    cout << "Restore previous game? (y/n): ";
    char choice;
    cin >> choice;
    return (choice == 'y' || choice == 'Y');
}

void endless()
{
    reset();
    if (chktorestore())
        loadgmstate();

    sf::RenderWindow window(sf::VideoMode(width * pix_sz, height * pix_sz), " Endless Mode ");
    window.setKeyRepeatEnabled(false);

    sf::Clock clock;
    float elapsedtime = 0.0f;

    while (window.isOpen())
        {sf::Event event;
        while (window.pollEvent(event))
            {if (event.type == sf::Event::Closed)
                {savegmstate();
                window.close();
                return;}
            // input by key handling
            if (event.type == sf::Event::KeyPressed)
                {switch (event.key.code)
                    {case sf::Keyboard::W: if (dir != 3) dir = 1; break;
                    case sf::Keyboard::D: if (dir != 4) dir = 2; break;
                    case sf::Keyboard::S: if (dir != 1) dir = 3; break;
                    case sf::Keyboard::A: if (dir != 2) dir = 4; break;
                    case sf::Keyboard::P: savegmstate(); break;
                    default: break;}}}

        // updation of game state
        float diff = clock.restart().asSeconds();
        elapsedtime += diff;

        if (elapsedtime >= endlesspd)
            {upd(false);
            elapsedtime = 0;}

        // check if game is finished
        if (gameend)
            {window.close();
            cout << "\nGame Over! Score: " << curendlesscr << endl;
            if (curendlesscr > endlesscr)
                {endlesscr = curendlesscr;
                cout << "New High Score!\n";}
            savescr();
            system("pause");
            break;}

        cout << "\rScore: " << curendlesscr << "     ";
        render(window);}
}

void level(int lvl)
{
    reset();
    initlvl(lvl);
    if (chktorestore())
        loadgmstate();

    sf::RenderWindow window(sf::VideoMode(width * pix_sz, height * pix_sz), " Level Mode ");
    window.setKeyRepeatEnabled(false);

    sf::Clock clock;
   float spd;
if (lvl == 1)
{
    spd = lvl1spd;
}
else if (lvl == 2)
{
    spd = lvl2spd;
}
else
{
    spd = lvl3spd;
}
    float elapsedtime = 0.0f;

    while (window.isOpen())
        {sf::Event event;
        while (window.pollEvent(event))
            {if (event.type == sf::Event::Closed)
                {savegmstate();
                window.close();
                return;}
            // to control key inputs
            if (event.type == sf::Event::KeyPressed)
                {switch (event.key.code)
                    {case sf::Keyboard::W: if (dir != 3) dir = 1; break;
                    case sf::Keyboard::D: if (dir != 4) dir = 2; break;
                    case sf::Keyboard::S: if (dir != 1) dir = 3; break;
                    case sf::Keyboard::A: if (dir != 2) dir = 4; break;
                    case sf::Keyboard::P: savegmstate(); break;
                    default: break;}}}

        // updation of game state
        float diff = clock.restart().asSeconds();
        elapsedtime += diff;

        if (elapsedtime >= spd)
            {upd(true);
            elapsedtime = 0;}

        // check if game is finshed
        if (gameend)
            {window.close();
            cout << "\nGame Over! Score: " << curlvlscr << endl;
            if (curlvlscr > lvlscr)
                {lvlscr = curlvlscr;
                cout << "New High Score!\n";}
            savescr();
            system("pause");
            break;}

        cout << "\rScore: " << curlvlscr << "     ";
        render(window);}
}

void displayscr()
{
    loadscr();
    cout << "\n=== High Scores ===\n"
         << "Endless: " << endlesscr << endl
         << "Level: " << lvlscr << endl
         << "Custom: " << customscr << endl
         << "=================\n"
         << "Press Enter to return...\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void selcolor()
{
    system("cls");
    cout << "Pick Snake Color:\n"
         << "1. Green\n"
         << "2. Red\n"
         << "3. Blue\n"
         << "4. Yellow\n"
         << "5. Back\n"
         << "Choice: ";

    int choice;
    cin >> choice;

    switch (choice)
        {case 1: snakecolor = sf::Color::Green; break;
        case 2: snakecolor = sf::Color::Red; break;
        case 3: snakecolor = sf::Color::Blue; break;
        case 4: snakecolor = sf::Color::Yellow; break;
        case 5: return;
        default: cout << "Invalid! Using Green.\n";
         snakecolor = sf::Color::Green; break;}
}

void plcwall()
{
    sf::RenderWindow window(sf::VideoMode(width * pix_sz, height * pix_sz), " Custom Wall Placement ");
    window.setKeyRepeatEnabled(true);

    int curX = width / 2;
    int curY = height / 2;

    sf::RectangleShape cursor(sf::Vector2f(pix_sz - 2, pix_sz - 2));
    cursor.setFillColor(sf::Color::Magenta);

    cout << "Use arrow keys and Enter to place walls. Press P when done.\n";
    cout << "Click window to control placement.\n";

    while (window.isOpen())
        {sf::Event event;
        while (window.pollEvent(event))
            {if (event.type == sf::Event::Closed)
                {window.close();
                return;}
            if (event.type == sf::Event::KeyPressed)
                {switch (event.key.code)
                    {case sf::Keyboard::Left:  if (curX > 0) curX--; break;
                    case sf::Keyboard::Right: if (curX < width - 1) curX++; break;
                    case sf::Keyboard::Up:    if (curY > 0) curY--; break;
                    case sf::Keyboard::Down:  if (curY < height - 1) curY++; break;
                    case sf::Keyboard::Return:
                        walls[curX][curY] = !walls[curX][curY];
                        break;
                    case sf::Keyboard::P:
                        window.close();
                        return;
                    default: break;}}
            if (event.type == sf::Event::GainedFocus)
                {window.setKeyRepeatEnabled(true);}}

        window.clear(sf::Color(144, 238, 144));

        // drawing inputted walls
        sf::RectangleShape wall(sf::Vector2f(pix_sz - 2, pix_sz - 2));
        wall.setFillColor(sf::Color::Blue);
        for (int x = 0; x < width; x++)
            {for (int y = 0; y < height; y++)
                {if (walls[x][y])
                    {wall.setPosition(x * pix_sz, y * pix_sz);
                    window.draw(wall);}}}

        // drawing placement cursor
        cursor.setPosition(curX * pix_sz, curY * pix_sz);
        window.draw(cursor);

        window.display();}
}

void custom()
{
    reset();
    plcwall();

    // custom speed
    int spdfrcustom;
    cout << "Enter spd (1-10, 1=slowest): ";
    cin >> spdfrcustom;
    spdfrcustom = max(1, min(10, spdfrcustom));
    spd = 200 - (spdfrcustom * 15);

    sf::RenderWindow window(sf::VideoMode(width * pix_sz, height * pix_sz), " Custom Mode ");
    window.setKeyRepeatEnabled(false);

    sf::Clock clock;
    float mvmntdelay = spd / 1000.0f;
    float elapsedtime = 0.0f;

    while (window.isOpen())
        {sf::Event event;
        while (window.pollEvent(event))
            {if (event.type == sf::Event::Closed)
                {window.close();
                return;}
            // input by key
            if (event.type == sf::Event::KeyPressed)
                {switch (event.key.code)
                    {case sf::Keyboard::W: if (dir != 3) dir = 1; break;
                    case sf::Keyboard::D: if (dir != 4) dir = 2; break;
                    case sf::Keyboard::S: if (dir != 1) dir = 3; break;
                    case sf::Keyboard::A: if (dir != 2) dir = 4; break;
                    default: break;}}}

        float diff = clock.restart().asSeconds();
        elapsedtime += diff;

        if (elapsedtime >= mvmntdelay)
            {upd(true);
            elapsedtime = 0;}

        if (gameend)
            {window.close();
            cout << "\nGame Over! Score: " << curcustomscr << endl;
            if (curcustomscr > customscr)
                {customscr = curcustomscr;
                cout << "New Custom High Score!\n";
                savescr();}
            system("pause");
            break;}

        cout << "\rScore: " << curcustomscr << "     ";
        render(window);}
}

int main()
{
    srand(static_cast<unsigned>(time(0)));
    loadscr();

    while (true)
        {system("cls");
        cout << "=== Snake Game ===\n"
             << "1. Pick Color\n"
             << "2. Endless Mode\n"
             << "3. Level Mode\n"
             << "4. Custom Mode\n"
             << "5. High Scores\n"
             << "6. Exit\n"
             << "=================\n"
             << "Choice: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
            {case 1: selcolor(); break;
            case 2: endless(); break;
            case 3:
                {system("cls");
                cout << "=== Level Mode ===\n"
                     << "1. Level 1\n"
                     << "2. Level 2\n"
                     << "3. Level 3\n"
                     << "4. Back\n"
                     << "=================\n"
                     << "Choice: ";

                int lvl;
                cin >> lvl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (lvl >= 1 && lvl <= 3) level(lvl);
                break;}
            case 4: custom(); break;
            case 5: displayscr(); break;
            case 6:
                cout << "Thanks for playing!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
                system("pause");
                break;}}
}
