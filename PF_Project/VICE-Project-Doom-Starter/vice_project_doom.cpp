#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;

const int screen_x = 1152;
const int screen_y = 896;

const int cell_size = 64;
const int height = 14;
const int width = 18;

// Player position means:
// player_x = horizontal centre of the character
// player_y = bottom/feet position of the character
const float PLAYER_HALF_WIDTH = 18.0f;
const float PLAYER_HEIGHT = 90.0f;
const float CROUCH_HEIGHT = 60.0f;

// ---------------- LEVEL DATA ----------------
// Every level has its own background picture, its own number of screens and its
// own maps. '#' = solid block, '.' = empty. A screen is 14 rows x 18 columns.
// To add level 3: draw level3Maps below, then fill in the "case 3" lines in
// roomCount(), backgroundFile() and loadRoom().

// LEVEL 1 (5 screens)
const char level1Maps[6][height][width + 1] =
{
    // ---- Screen 1 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "...........#######",
        "############.....",
        "..................",
    },
    // ---- Screen 2 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "##............####",
        ".....#############",
        "...####...........",
    },
    // ---- Screen 3 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "###########....###",
        ".............###..",
        "..................",
    },
    // ---- Screen 4 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "###########....###",
        ".............####.",
        "..................",
    },
    // ---- Screen 5 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        ".......####.......",
        ".....#.......#####",
        "#####.............",
    },
    //----Screen 6-------
     {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "......$###########",
        "......$...........",
        "####..$...........",
    },
};

// LEVEL 2 (5 screens)
const char level2Maps[5][height][width + 1] =
{
    // ---- Screen 1 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "##################",
        "..................",
    },
    // ---- Screen 2 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "...#######....####",
        "..................",
        ".#########........",
        "..................",
    },
    // ---- Screen 3 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "...............###",
        "....###...........",
        "##................",
        "....#######.......",
        "...............###",
        "..................",
    },
    // ---- Screen 4 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        ".....########.....",
        "##................",
        "..................",
        "...##.....#####...",
        "..................",
        "###.............##",
        "..................",
    },
    // ---- Screen 5 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "......##########..",
        "###...............",
        "..................",
        "..................",
        "#######...........",
        ".........#########",
    },
};

    
// How many screens a level has.
int roomCount(int level)
{
    switch (level)
    {
        case 1: return 6;
        case 2: return 5;
        // case 3: return ...;
    }
    return 1;
}

// Background picture of a level.
const char* backgroundFile(int level)
{
    switch (level)
    {
        case 1: return "Data/level_1_final.png";
        case 2: return "Data/level_2.jpg";          // <- put your level 2 file name here
        case 3: return "Data/level_3.jpg";
    }
    return "";
}

// Width (in picture pixels) of one screen slice of the background.
// Level 1 keeps your original 314 px. Other levels split the picture evenly.
int roomWidth(int level, int imageWidth)
{
    if (level == 1)
        return 314;

    return imageWidth / roomCount(level);
}

// Copies the map of one screen of one level into the live level array (lvl).
void loadRoom(char** lvl, int level, int room)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            switch (level)
            {
                case 1: lvl[i][j] = level1Maps[room][i][j]; break;
                case 2: lvl[i][j] = level2Maps[room][i][j]; break;
                // case 3: lvl[i][j] = level3Maps[room][i][j]; break;
                default: lvl[i][j] = '.'; break;
            }
        }
    }
}



bool isSolid(char** lvl, int row, int col)
{
    // Outside the map is treated as empty here.
    // Screen-edge handling will be added with the level system.
    if (row < 0 || row >= height || col < 0 || col >= width)
        return false;

    return lvl[row][col] == '#';
}

void display_level(RenderWindow& window, char** lvl,
                   Sprite& bgSprite, Sprite& blockSprite, Sprite& ladderSprite)
{
    window.draw(bgSprite);

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (lvl[i][j] == '#')
            {
                blockSprite.setPosition(
                    static_cast<float>(j * cell_size),
                    static_cast<float>(i * cell_size)
                );
                window.draw(blockSprite);
            }
               if (lvl[i][j] == '$')
            {
                blockSprite.setPosition(
                    static_cast<float>(j * cell_size),
                    static_cast<float>(i * cell_size)
                );
                window.draw(ladderSprite);
            }
        }
    }
}


bool touchesSolidHorizontally(char** lvl, float nextX,
                              float playerY, float playerHeight)
{
    float left = nextX - PLAYER_HALF_WIDTH;
    float right = nextX + PLAYER_HALF_WIDTH;

    float top = playerY - playerHeight;
    float middle = top + playerHeight / 2.0f;
    float bottom = playerY - 2.0f;

    int leftCol = static_cast<int>(floor(left / cell_size));
    int rightCol = static_cast<int>(floor(right / cell_size));

    int topRow = static_cast<int>(floor(top / cell_size));
    int middleRow = static_cast<int>(floor(middle / cell_size));
    int bottomRow = static_cast<int>(floor(bottom / cell_size));

    if (isSolid(lvl, topRow, leftCol) ||
        isSolid(lvl, middleRow, leftCol) ||
        isSolid(lvl, bottomRow, leftCol) ||
        isSolid(lvl, topRow, rightCol) ||
        isSolid(lvl, middleRow, rightCol) ||
        isSolid(lvl, bottomRow, rightCol))
    {
        return true;
    }

    return false;
}

  // Player Gravity for ground 

  void player_gravity(char** lvl, float& playerY, float& velocityY,
                    bool& onGround, float gravity,
                    float terminalVelocity, float playerX,
                    float playerHeight)
{
    float nextY = playerY + velocityY;

    if (velocityY >= 0)
    {
        // Check the floor under the player's left, centre and right.
        float left = playerX - PLAYER_HALF_WIDTH;
        float middle = playerX;
        float right = playerX + PLAYER_HALF_WIDTH;

        int nextRow = static_cast<int>(floor(nextY / cell_size));

        int leftCol = static_cast<int>(floor(left / cell_size));
        int middleCol = static_cast<int>(floor(middle / cell_size));
        int rightCol = static_cast<int>(floor(right / cell_size));

        if (isSolid(lvl, nextRow, leftCol) ||
            isSolid(lvl, nextRow, middleCol) ||
            isSolid(lvl, nextRow, rightCol))
        {
            // Put the player's feet exactly on top of the block.
            playerY = static_cast<float>(nextRow * cell_size);
            velocityY = 0;
            onGround = true;
        }
        else
        {
            playerY = nextY;
            onGround = false;
        }
    }
    else
    {
        // Check the player's head while jumping upward.
        float nextTop = nextY - playerHeight;

        int headRow = static_cast<int>(floor(nextTop / cell_size));
        int leftCol = static_cast<int>(
            floor((playerX - PLAYER_HALF_WIDTH) / cell_size)
        );
        int middleCol = static_cast<int>(floor(playerX / cell_size));
        int rightCol = static_cast<int>(
            floor((playerX + PLAYER_HALF_WIDTH) / cell_size)
        );

        if (isSolid(lvl, headRow, leftCol) ||
            isSolid(lvl, headRow, middleCol) ||
            isSolid(lvl, headRow, rightCol))
        {
            // Stop the player just below the block.
            playerY = static_cast<float>((headRow + 1) * cell_size)
                      + playerHeight;
            velocityY = 0;
        }
        else
        {
            playerY = nextY;
        }

        onGround = false;
    }

    if (!onGround)
    {
        velocityY += gravity;

        if (velocityY > terminalVelocity)
            velocityY = terminalVelocity;
    }
}


  // Finds the first solid block below the given x position, so the player
// starts standing on it (works for every level).
float findStartY(char** lvl, float x)
{
    int col = static_cast<int>(x / cell_size);
    int row = 0;

    while (row < height - 1 && !isSolid(lvl, row, col))
        row++;

    return static_cast<float>(row * cell_size);
}

// Loads the background and the first screen of a level.
bool loadLevel(int level, char** lvl, Texture& bgTex, Sprite& bgSprite,
               int& currentRoom, int& roomSize, int& roomW, int& imgH,
               float& scale)
{
    // Load background
    if (!bgTex.loadFromFile(backgroundFile(level)))
        return false;

    bgTex.setSmooth(false);

    // Get room information
    roomSize = roomCount(level);
    roomW = roomWidth(level, bgTex.getSize().x);
    imgH = bgTex.getSize().y;
    currentRoom = 0;

    // Set background texture
    bgSprite.setTexture(bgTex);

    // Display only the current room
    bgSprite.setTextureRect(
        IntRect(0, 0, roomW, imgH)
    );

    // Scale to window dimensions
    float scaleX = static_cast<float>(screen_x) / roomW;
    float scaleY = static_cast<float>(screen_y) / imgH;

    bgSprite.setScale(scaleX, scaleY);

    // Start from top-left corner
    bgSprite.setPosition(0.f, 0.f);

    scale = scaleX;

    // Load map
    loadRoom(lvl, level, currentRoom);

    return true;
}

  

int main()
{
    RenderWindow window(    
        VideoMode(screen_x, screen_y),
        "VICE: Project Doom Game",
        Style::Titlebar | Style::Close
    );

    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

  
    // ---------------- LEVEL MAP + BACKGROUND ----------------

    char** lvl = new char*[height];

    for (int i = 0; i < height; i++)
        lvl[i] = new char[width];

    int currentLevel = 1;        // 1, 2, 3 ...
    int currentRoom = 0;
    int roomSize = 1;            // screens in this level (set by loadLevel)
    int roomW = 1;               // width of one screen slice of the picture
    int imgH = 1;                // height of the picture
    float scale = 1.f;

    Texture bgTex;
    Sprite bgSprite;

    if (!loadLevel(currentLevel, lvl, bgTex, bgSprite,
                   currentRoom, roomSize, roomW, imgH, scale))
    {
        cout << "Error: Could not load " << backgroundFile(currentLevel) << endl;
        for (int i = 0; i < height; i++) delete[] lvl[i];
        delete[] lvl;
        return 1;
    }

    // ---------------- BLOCK ----------------

    Texture blockTexture;
    Sprite blockSprite;

    if (!blockTexture.loadFromFile("Data/block2.jpg"))
    {
        cout << "Error: Could not load Data/block1.png" << endl;

        for (int i = 0; i < height; i++)
            delete[] lvl[i];

        delete[] lvl;
        return 1;
    }

    blockSprite.setTexture(blockTexture);

    Vector2u blockSize = blockTexture.getSize();

    if (blockSize.x > 0 && blockSize.y > 0)
    {
        blockSprite.setScale(
            static_cast<float>(cell_size) / blockSize.x,
            static_cast<float>(cell_size) / blockSize.y
        );
    }

    // ---------------- Ladder ----------------

    Texture ladderTexture;
    Sprite ladderSprite;

    if (!ladderTexture.loadFromFile("Data/ladder_sprite.png"))
    {
        cout << "Error: Could not load Data/ladder_sprite.png" << endl;
    }

    ladderSprite.setTexture(ladderTexture);

    // ---------------- MUSIC ----------------

    Music lvlMusic;

    if (lvlMusic.openFromFile("Data/mus.ogg"))
    {
        lvlMusic.setVolume(50);
        lvlMusic.setLoop(true);
        lvlMusic.play();
    }
    else
    {
        cout << "Warning: Could not load Data/mus.ogg" << endl;
    }


    // ---------------- PLAYER TEXTURE ----------------

    Texture PlayerTexture;

    if (!PlayerTexture.loadFromFile("Data/mainCharacter.png"))
    {
        cout << "Error: Could not load Data/mainCharacter.png" << endl;

        lvlMusic.stop();

        for (int i = 0; i < height; i++)
            delete[] lvl[i];

        delete[] lvl;
        return 1;
    }

    Sprite PlayerSprite1;
    Sprite PlayerSprite2;
    Sprite PlayerSprite3;
    Sprite PlayerSprite4;
    Sprite PlayerSprite5;
    Sprite PlayerSprite6;
    Sprite PlayerSprite7;

    PlayerSprite1.setTexture(PlayerTexture);
    PlayerSprite1.setTextureRect(IntRect(16, 10, 15, 33));
    PlayerSprite1.setOrigin(8, 33);

    PlayerSprite2.setTexture(PlayerTexture);
    PlayerSprite2.setTextureRect(IntRect(50, 13, 23, 30));
    PlayerSprite2.setOrigin(12, 30);

    PlayerSprite3.setTexture(PlayerTexture);
    PlayerSprite3.setTextureRect(IntRect(89, 12, 13, 31));
    PlayerSprite3.setOrigin(7, 31);

    PlayerSprite4.setTexture(PlayerTexture);
    PlayerSprite4.setTextureRect(IntRect(114, 13, 23, 30));
    PlayerSprite4.setOrigin(12, 30);

    PlayerSprite5.setTexture(PlayerTexture);
    PlayerSprite5.setTextureRect(IntRect(89, 12, 13, 31));
    PlayerSprite5.setOrigin(7, 31);

    PlayerSprite6.setTexture(PlayerTexture);
    PlayerSprite6.setTextureRect(IntRect(179, 9, 17, 34));
    PlayerSprite6.setOrigin(9, 34);

    PlayerSprite7.setTexture(PlayerTexture);
    PlayerSprite7.setTextureRect(IntRect(209, 21, 18, 22));
    PlayerSprite7.setOrigin(9, 22);

    // ---------------- PLAYER VARIABLES ----------------

    float player_x = 100.0f;
   // float player_y = 13.0f * cell_size; // Feet are on top of row 13.
    float player_y = findStartY(lvl, player_x) - 4.0f; // feet on the first platform
    const float gravity = 0.8f;
    float velocityY = 0.0f;
    const float terminalVelocity = 18.0f;
    const float jumpStrength = 16.0f;
    const float moveSpeed = 4.0f;

    bool onGround = true;
    bool jumping = false;
    bool sitting = false;

    int facing = 1;       // 1 = right, -1 = left
    int current = 1;      // Current player sprite
    int step = 0;

    Clock animationClock;

    // ---------------- GAME LOOP ----------------

    Event event;
    sf::Clock clock;
    while (window.isOpen())
    {  
        float dt = clock.restart().asSeconds();
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape)
                    window.close();

                // Jump only when standing on a platform.
                if (event.key.code == Keyboard::Up &&
                    onGround && !sitting)
                {
                    velocityY = -jumpStrength;
                    onGround = false;
                    jumping = true;
                    current = 6;
                }
            }
        }
       if (player_y - PLAYER_HALF_WIDTH > screen_y){
         window.close();   //outside gravity end
       }
        
      // ---------------- INPUT ----------------

        bool moving = false;

        sitting = Keyboard::isKeyPressed(Keyboard::Down) && onGround;

        if (Keyboard::isKeyPressed(Keyboard::Right) && !sitting)
        {
            facing = 1;
            moving = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Left) && !sitting)
        {
            facing = -1;
            moving = true;
        }

        // ---------------- HORIZONTAL MOVEMENT ----------------

        if (moving)
        {
            float nextX = player_x + moveSpeed * facing;

            float currentHeight = sitting ? CROUCH_HEIGHT : PLAYER_HEIGHT;

            if (!touchesSolidHorizontally(
                    lvl, nextX, player_y, currentHeight))
            {
                player_x = nextX;
            }

            if (onGround && !sitting)
            {
                if (animationClock.getElapsedTime().asMilliseconds() > 100)
                {
                    step++;
                    current = 2 + (step / 2) % 4;
                    animationClock.restart();
                }
            }
        }

        // Keep the player inside the current screen for now.
        // Flip-screen transitions will replace this boundary behaviour later.
        if (player_x < PLAYER_HALF_WIDTH)
            player_x = PLAYER_HALF_WIDTH;

        if (player_x > screen_x - PLAYER_HALF_WIDTH)
            player_x = screen_x - PLAYER_HALF_WIDTH;

        // ---------------- VERTICAL MOVEMENT ----------------

        float currentHeight = sitting ? CROUCH_HEIGHT : PLAYER_HEIGHT;

        player_gravity(
            lvl,
            player_y,
            velocityY,
            onGround,
            gravity,
            terminalVelocity,
            player_x,
            currentHeight
        );

        jumping = !onGround;

        // ---------------- ANIMATION STATE ----------------

        if (sitting)
        {
            current = 7;
        }
        else if (jumping)
        {
            current = 6;
        }
        else if (!moving)
        {
            current = 1;
        }

        // Player reaches RIGHT edge -> Instant switch to next screen
if (player_x + PLAYER_HALF_WIDTH >= screen_x)
{
    if (currentRoom < roomSize - 1)
    {
        currentRoom++;
        bgSprite.setTextureRect(IntRect(currentRoom * roomW, 0, roomW, imgH));
        loadRoom(lvl, currentLevel, currentRoom);
        player_x = PLAYER_HALF_WIDTH + 5.f; // Appear immediately on the left side of the new screen
    }
    else
    {
        player_x = screen_x - PLAYER_HALF_WIDTH; // Stop at the end of Room 3
    }
}

// Player reaches LEFT edge -> Instant switch to previous screen
else if (player_x - PLAYER_HALF_WIDTH <= 0.f)
{
    if (currentRoom > 0)
    {
        currentRoom--;
        bgSprite.setTextureRect(IntRect(currentRoom * roomW, 0, roomW, imgH));
        loadRoom(lvl, currentLevel, currentRoom);
        player_x = screen_x - PLAYER_HALF_WIDTH - 5.f; // Appear immediately on the right side
    }
    else
    {
        player_x = PLAYER_HALF_WIDTH; // Stop at the start of Room 1
    }
}

        // ---------------- DRAW ----------------

        window.clear();

        display_level(window, lvl, bgSprite , blockSprite, ladderSprite);

        Vector2f position(player_x, player_y);
        Vector2f scale(3.0f * facing, 3.0f);

        PlayerSprite1.setPosition(position);
        PlayerSprite1.setScale(scale);

        PlayerSprite2.setPosition(position);
        PlayerSprite2.setScale(scale);

        PlayerSprite3.setPosition(position);
        PlayerSprite3.setScale(scale);

        PlayerSprite4.setPosition(position);
        PlayerSprite4.setScale(scale);

        PlayerSprite5.setPosition(position);
        PlayerSprite5.setScale(scale);

        PlayerSprite6.setPosition(position);
        PlayerSprite6.setScale(scale);

        PlayerSprite7.setPosition(position);
        PlayerSprite7.setScale(scale);

        if (current == 1) window.draw(PlayerSprite1);
        if (current == 2) window.draw(PlayerSprite2);
        if (current == 3) window.draw(PlayerSprite3);
        if (current == 4) window.draw(PlayerSprite4);
        if (current == 5) window.draw(PlayerSprite5);
        if (current == 6) window.draw(PlayerSprite6);
        if (current == 7) window.draw(PlayerSprite7);

        window.display();
    }

    // ---------------- CLEANUP ----------------

    lvlMusic.stop();

    for (int i = 0; i < height; i++)
    {
        delete[] lvl[i];
    }

    delete[] lvl;

    return 0;
}
