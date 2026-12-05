#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;
int score = 0;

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

// ---------------- ENEMY & COMBAT CONSTANTS ----------------
const int MAX_ENEMIES = 10;
const int MAX_ENEMY_BULLETS = 20;
const int MAX_PLAYER_BULLETS = 5;

const int ENEMY_SPIKED_CRAWLER = 1;
const int ENEMY_BLUE_JUMPER    = 2;
const int ENEMY_FLYING_INSECT  = 3;
const int ENEMY_LEOPARD        = 4;
const int ENEMY_GREEN_SHOOTER  = 5;
const int ENEMY_TRIBAL_WARRIOR = 6;
const int ENEMY_LEAPING_FISH   = 7;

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
        "#..............###",
        ".....#########....",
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
        "##########.....###",
        "............####..",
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
        "##......####...###",
        "............#..###",
        "...#######.......#",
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
        ".....##.......####",
        "..................",
        "#####....####.....",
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
        ".....$.###########",
        ".....$............",
        "####.$............",
    },
};

// LEVEL 1 BOSS SCREEN (black background, ladder hangs down from the top)
const char level1Boss[height][width + 1] =
{
    "......$...........",
    "......$...........",
    "......$...........",
    "......$...........",
    "..................",
    "#####....#..##....",
    "...............###",
    ".......#..##......",
    "..................",
    "#####.............",
    "......#...........",
    "..................",
    "##################",
    "..................",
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
// If boss is true, the boss screen map is loaded instead.
void loadRoom(char** lvl, int level, int room, bool boss = false)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (boss)
            {
                // For now every level uses the level 1 boss map.
                lvl[i][j] = level1Boss[i][j];
                continue;
            }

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

 // ------------Ladder helper function-------
bool isLadder(char** lvl, int row, int col)
{
    if (row < 0 || row >= height || col < 0 || col >= width) return false;
    return lvl[row][col] == '$';
}

// Top cell of a ladder (a ladder cell with no ladder above it).
bool ladderTop(char** lvl, int row, int col)
{
    return isLadder(lvl, row, col) && !isLadder(lvl, row - 1, col);
}

// Returns the ladder column the player overlaps, or -1 if none.
// Checks body rows AND the cell just below the feet (so you can climb down from the top).
int ladderColumn(char** lvl, float x, float feetY, float h)
{
    int col = (int)floor(x / cell_size);
    int topRow = (int)floor((feetY - h) / cell_size);
    int botRow = (int)floor((feetY + 2.0f) / cell_size);
    for (int r = topRow; r <= botRow; r++)
        if (isLadder(lvl, r, col)) return col;
    return -1;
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
                   Sprite& bgSprite, Sprite& blockSprite, Sprite& ladderSprite,
                   bool bossRoom)
{
    // In the boss room no background is drawn, so the black clear colour shows.
    if (!bossRoom)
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
                ladderSprite.setPosition(float(j * cell_size), float(i * cell_size));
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
            isSolid(lvl, nextRow, rightCol) ||
            (ladderTop(lvl, nextRow, middleCol) &&
             playerY <= nextRow * cell_size))      // only land on a ladder top from above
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

// ---------------- ENEMY & COLLISION FUNCTIONS ----------------

// Checks if two boxes overlap. (x, y) is the bottom-center of each box.
bool boxesOverlap(float x1, float y1, float w1, float h1,
                  float x2, float y2, float w2, float h2)
{
    float left1   = x1 - w1 / 2.0f;
    float right1  = x1 + w1 / 2.0f;
    float top1    = y1 - h1;
    float bottom1 = y1;

    float left2   = x2 - w2 / 2.0f;
    float right2  = x2 + w2 / 2.0f;
    float top2    = y2 - h2;
    float bottom2 = y2;

    if (left1 < right2 && right1 > left2 && top1 < bottom2 && bottom1 > top2)
        return true;

    return false;
}

// Gives the hitbox width and height for each of the 7 enemy types.
void getEnemySize(int type, float& w, float& h)
{
    switch (type)
    {
        case ENEMY_SPIKED_CRAWLER: w = 52.0f; h = 54.0f; break;
        case ENEMY_BLUE_JUMPER:    w = 36.0f; h = 82.0f; break;
        case ENEMY_FLYING_INSECT:  w = 52.0f; h = 38.0f; break;
        case ENEMY_LEOPARD:        w = 56.0f; h = 38.0f; break;
        case ENEMY_GREEN_SHOOTER:  w = 40.0f; h = 82.0f; break;
        case ENEMY_TRIBAL_WARRIOR: w = 38.0f; h = 80.0f; break;
        case ENEMY_LEAPING_FISH:   w = 44.0f; h = 64.0f; break;
        default:                   w = 40.0f; h = 50.0f; break;
    }
}

// Checks if there is a solid floor block just ahead of an enemy so it stays on its platform.
bool hasFloorAhead(char** lvl, float x, float y, int dir, float halfW)
{
    float checkX = x + dir * (halfW + 6.0f);
    int col = static_cast<int>(floor(checkX / cell_size));
    int rowBelow = static_cast<int>(floor((y + 4.0f) / cell_size));
    return isSolid(lvl, rowBelow, col);
}

// Checks if an enemy hits a solid wall horizontally.
bool enemyHitsWall(char** lvl, float nextX, float y, float halfW, float h)
{
    float left = nextX - halfW;
    float right = nextX + halfW;
    float top = y - h + 4.0f;
    float mid = y - h / 2.0f;
    float bot = y - 4.0f;

    int leftCol = static_cast<int>(floor(left / cell_size));
    int rightCol = static_cast<int>(floor(right / cell_size));
    int topRow = static_cast<int>(floor(top / cell_size));
    int midRow = static_cast<int>(floor(mid / cell_size));
    int botRow = static_cast<int>(floor(bot / cell_size));

    if (isSolid(lvl, topRow, leftCol) || isSolid(lvl, midRow, leftCol) || isSolid(lvl, botRow, leftCol) ||
        isSolid(lvl, topRow, rightCol) || isSolid(lvl, midRow, rightCol) || isSolid(lvl, botRow, rightCol))
    {
        return true;
    }
    return false;
}

// Adds one enemy into the active enemy arrays.
void addEnemy(int type, float x, float y, int dir,
              int enemyType[], float enemyX[], float enemyY[], float enemyBaseY[],
              float enemyVX[], float enemyVY[], int enemyDir[],
              bool enemyAlive[], bool enemyOnGround[], bool enemyFired[],
              int enemyTimer[], int& enemyCount)
{
    if (enemyCount >= MAX_ENEMIES)
        return;

    int i = enemyCount;
    enemyType[i]     = type;
    enemyX[i]        = x;
    enemyY[i]        = y;
    enemyBaseY[i]    = y;
    enemyVX[i]       = 0.0f;
    enemyVY[i]       = 0.0f;
    enemyDir[i]      = dir;
    enemyAlive[i]    = true;
    enemyOnGround[i] = true;
    enemyFired[i]    = false;
    enemyTimer[i]    = 0;
    enemyCount++;
}

// Fires one projectile from an enemy (Green Shooter bolt or Leaping Fish fireball).
void spawnEnemyBullet(float x, float y, float vx, float vy, int kind,
                      bool eBulletActive[], float eBulletX[], float eBulletY[],
                      float eBulletVX[], float eBulletVY[], int eBulletKind[])
{
    for (int b = 0; b < MAX_ENEMY_BULLETS; b++)
    {
        if (!eBulletActive[b])
        {
            eBulletActive[b] = true;
            eBulletX[b]      = x;
            eBulletY[b]      = y;
            eBulletVX[b]     = vx;
            eBulletVY[b]     = vy;
            eBulletKind[b]   = kind;
            break;
        }
    }
}

// Places all enemies for the current level and screen (matching Level 1 layout + all 7 enemy types).
void loadEnemiesForRoom(int level, int room, bool bossRoom,
                        int enemyType[], float enemyX[], float enemyY[], float enemyBaseY[],
                        float enemyVX[], float enemyVY[], int enemyDir[],
                        bool enemyAlive[], bool enemyOnGround[], bool enemyFired[],
                        int enemyTimer[], int& enemyCount,
                        bool eBulletActive[], bool pBulletActive[])
{
    enemyCount = 0;
    for (int i = 0; i < MAX_ENEMIES; i++)
        enemyAlive[i] = false;

    for (int b = 0; b < MAX_ENEMY_BULLETS; b++)
        eBulletActive[b] = false;

    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
        pBulletActive[b] = false;

    if (bossRoom)
    {
        addEnemy(ENEMY_GREEN_SHOOTER, 220.0f, 5.0f * cell_size, 1,
                 enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        addEnemy(ENEMY_BLUE_JUMPER, 580.0f, 12.0f * cell_size, -1,
                 enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        addEnemy(ENEMY_LEOPARD, 860.0f, 12.0f * cell_size, -1,
                 enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        return;
    }

    if (level == 1)
    {
        if (room == 0) // Screen 1: Spiked Crawler & Blue Jumping Enemy
        {
            addEnemy(ENEMY_SPIKED_CRAWLER, 460.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 940.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 1) // Screen 2: Flying Insects, Spiked Crawler & Blue Jumper
        {
            addEnemy(ENEMY_FLYING_INSECT, 240.0f, 520.0f, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_SPIKED_CRAWLER, 540.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 780.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 940.0f, 480.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 2) // Screen 3: Blue Jumper, Leaping Fish & Flying Insect
        {
            addEnemy(ENEMY_BLUE_JUMPER, 440.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEAPING_FISH, 700.0f, static_cast<float>(screen_y + 40), -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 840.0f, 500.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 3) // Screen 4: Leopard, Green Shooter & Flying Insect
        {
            addEnemy(ENEMY_LEOPARD, 520.0f, 13.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 640.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 880.0f, 510.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 4) // Screen 5: Leaping Fish, Tribal Warrior & Green Shooter
        {
            addEnemy(ENEMY_LEAPING_FISH, 500.0f, static_cast<float>(screen_y + 40), -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 700.0f, 13.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 1020.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 5) // Screen 6: Spiked Crawler, Leopard & Tribal Warrior
        {
            addEnemy(ENEMY_SPIKED_CRAWLER, 600.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEOPARD, 880.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 1040.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
    }
    else if (level == 2)
    {
        if (room == 0)
        {
            addEnemy(ENEMY_LEOPARD, 500.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 920.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 1)
        {
            addEnemy(ENEMY_LEOPARD, 420.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 1020.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 720.0f, 460.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else
        {
            addEnemy(ENEMY_TRIBAL_WARRIOR, 550.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 840.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
    }
}

// Updates movement for all 7 enemy types, projectiles, and collisions with the hero.
void updateEnemiesAndCombat(char** lvl, float& player_x, float& player_y,
                            float& velocityY, float currentHeight, int facing,
                            int& playerLife, int& hurtTimer, int& score,
                            int attackTimer,
                            int enemyCount, int enemyType[], float enemyX[], float enemyY[],
                            float enemyBaseY[], float enemyVX[], float enemyVY[],
                            int enemyDir[], bool enemyAlive[], bool enemyOnGround[],
                            bool enemyFired[], int enemyTimer[],
                            bool eBulletActive[], float eBulletX[], float eBulletY[],
                            float eBulletVX[], float eBulletVY[], int eBulletKind[],
                            bool pBulletActive[], float pBulletX[], float pBulletY[], float pBulletVX[])
{
    // 1. Update each enemy according to its type
    for (int i = 0; i < enemyCount; i++)
    {
        if (!enemyAlive[i])
            continue;

        enemyTimer[i]++;

        float ew = 40.0f, eh = 50.0f;
        getEnemySize(enemyType[i], ew, eh);
        float halfW = ew / 2.0f;

        if (enemyType[i] == ENEMY_SPIKED_CRAWLER)
        {
            // Crawls back and forth along its platform
            float speed = 2.0f;
            float nextX = enemyX[i] + enemyDir[i] * speed;

            if (nextX < halfW + 10.0f || nextX > screen_x - halfW - 10.0f ||
                enemyHitsWall(lvl, nextX, enemyY[i], halfW, eh) ||
                !hasFloorAhead(lvl, enemyX[i], enemyY[i], enemyDir[i], halfW))
            {
                enemyDir[i] = -enemyDir[i];
            }
            else
            {
                enemyX[i] = nextX;
            }
        }
        else if (enemyType[i] == ENEMY_BLUE_JUMPER)
        {
            // Bounces continuously toward Quinn Hart
            if (enemyOnGround[i])
            {
                enemyDir[i] = (player_x < enemyX[i]) ? -1 : 1;
                if (enemyTimer[i] >= 18)
                {
                    enemyVY[i] = -13.0f;
                    enemyVX[i] = enemyDir[i] * 3.4f;
                    enemyOnGround[i] = false;
                    enemyTimer[i] = 0;
                }
            }
            else
            {
                float nextX = enemyX[i] + enemyVX[i];
                if (nextX > halfW + 4.0f && nextX < screen_x - halfW - 4.0f &&
                    !enemyHitsWall(lvl, nextX, enemyY[i], halfW, eh))
                {
                    enemyX[i] = nextX;
                }
                else
                {
                    enemyVX[i] = 0.0f;
                }

                float nextY = enemyY[i] + enemyVY[i];
                if (enemyVY[i] >= 0.0f)
                {
                    int row = static_cast<int>(floor(nextY / cell_size));
                    int leftCol = static_cast<int>(floor((enemyX[i] - halfW) / cell_size));
                    int rightCol = static_cast<int>(floor((enemyX[i] + halfW) / cell_size));
                    if (isSolid(lvl, row, leftCol) || isSolid(lvl, row, rightCol))
                    {
                        enemyY[i] = static_cast<float>(row * cell_size);
                        enemyVY[i] = 0.0f;
                        enemyVX[i] = 0.0f;
                        enemyOnGround[i] = true;
                        enemyTimer[i] = 0;
                    }
                    else
                    {
                        enemyY[i] = nextY;
                    }
                }
                else
                {
                    enemyY[i] = nextY;
                }

                enemyVY[i] += 0.65f;
                if (enemyVY[i] > 14.0f) enemyVY[i] = 14.0f;

                if (enemyY[i] > screen_y + 80.0f)
                    enemyAlive[i] = false;
            }
        }
        else if (enemyType[i] == ENEMY_FLYING_INSECT)
        {
            // Flies horizontally in the air with a smooth up-and-down wave
            float speed = 2.6f;
            float nextX = enemyX[i] + enemyDir[i] * speed;
            if (nextX < halfW + 20.0f || nextX > screen_x - halfW - 20.0f)
            {
                enemyDir[i] = -enemyDir[i];
            }
            else
            {
                enemyX[i] = nextX;
            }
            enemyY[i] = enemyBaseY[i] + sin(enemyTimer[i] * 0.08f) * 32.0f;
        }
        else if (enemyType[i] == ENEMY_LEOPARD)
        {
            // Fast low predator: sprints toward Hart and leaps when in range
            if (enemyOnGround[i])
            {
                float distX = player_x - enemyX[i];
                float distY = fabs(player_y - enemyY[i]);
                enemyDir[i] = (distX < 0.0f) ? -1 : 1;

                if (fabs(distX) < 240.0f && distY < 130.0f && enemyTimer[i] > 20)
                {
                    // Pounce toward player
                    enemyVY[i] = -10.5f;
                    enemyVX[i] = enemyDir[i] * 5.5f;
                    enemyOnGround[i] = false;
                    enemyTimer[i] = 0;
                }
                else
                {
                    float speed = 4.2f;
                    float nextX = enemyX[i] + enemyDir[i] * speed;
                    if (nextX > halfW + 10.0f && nextX < screen_x - halfW - 10.0f &&
                        !enemyHitsWall(lvl, nextX, enemyY[i], halfW, eh) &&
                        hasFloorAhead(lvl, enemyX[i], enemyY[i], enemyDir[i], halfW))
                    {
                        enemyX[i] = nextX;
                    }
                }
            }
            else
            {
                float nextX = enemyX[i] + enemyVX[i];
                if (nextX > halfW + 4.0f && nextX < screen_x - halfW - 4.0f &&
                    !enemyHitsWall(lvl, nextX, enemyY[i], halfW, eh))
                {
                    enemyX[i] = nextX;
                }

                float nextY = enemyY[i] + enemyVY[i];
                if (enemyVY[i] >= 0.0f)
                {
                    int row = static_cast<int>(floor(nextY / cell_size));
                    int leftCol = static_cast<int>(floor((enemyX[i] - halfW) / cell_size));
                    int rightCol = static_cast<int>(floor((enemyX[i] + halfW) / cell_size));
                    if (isSolid(lvl, row, leftCol) || isSolid(lvl, row, rightCol))
                    {
                        enemyY[i] = static_cast<float>(row * cell_size);
                        enemyVY[i] = 0.0f;
                        enemyVX[i] = 0.0f;
                        enemyOnGround[i] = true;
                        enemyTimer[i] = 0;
                    }
                    else
                    {
                        enemyY[i] = nextY;
                    }
                }
                else
                {
                    enemyY[i] = nextY;
                }

                enemyVY[i] += 0.65f;
                if (enemyVY[i] > 14.0f) enemyVY[i] = 14.0f;

                if (enemyY[i] > screen_y + 80.0f)
                    enemyAlive[i] = false;
            }
        }
        else if (enemyType[i] == ENEMY_GREEN_SHOOTER)
        {
            // Stationed on platform; faces player and fires straight bolts
            enemyDir[i] = (player_x < enemyX[i]) ? -1 : 1;
            if (enemyTimer[i] >= 90)
            {
                spawnEnemyBullet(enemyX[i] + enemyDir[i] * 24.0f,
                                 enemyY[i] - 32.0f,
                                 enemyDir[i] * 6.0f, 0.0f, 1,
                                 eBulletActive, eBulletX, eBulletY, eBulletVX, eBulletVY, eBulletKind);
                enemyTimer[i] = 0;
            }
        }
        else if (enemyType[i] == ENEMY_TRIBAL_WARRIOR)
        {
            // Marches along platform; speeds up toward Hart when close
            float distX = player_x - enemyX[i];
            float speed = 2.0f;
            if (fabs(distX) < 220.0f && fabs(player_y - enemyY[i]) < 90.0f)
            {
                enemyDir[i] = (distX < 0.0f) ? -1 : 1;
                speed = 2.8f;
            }

            float nextX = enemyX[i] + enemyDir[i] * speed;
            if (nextX < halfW + 10.0f || nextX > screen_x - halfW - 10.0f ||
                enemyHitsWall(lvl, nextX, enemyY[i], halfW, eh) ||
                !hasFloorAhead(lvl, enemyX[i], enemyY[i], enemyDir[i], halfW))
            {
                enemyDir[i] = -enemyDir[i];
            }
            else
            {
                enemyX[i] = nextX;
            }
        }
        else if (enemyType[i] == ENEMY_LEAPING_FISH)
        {
            // Jumps out of the water, shoots a fireball at peak height, and dives back down
            enemyDir[i] = (player_x < enemyX[i]) ? -1 : 1;

            if (enemyOnGround[i])
            {
                // Waiting underwater before next leap
                if (enemyTimer[i] >= 40)
                {
                    enemyVY[i] = -19.5f;
                    enemyOnGround[i] = false;
                    enemyFired[i] = false;
                    enemyTimer[i] = 0;
                }
            }
            else
            {
                enemyY[i] += enemyVY[i];
                enemyVY[i] += 0.45f;

                // Shoot fireball near the peak of the jump
                if (!enemyFired[i] && enemyVY[i] >= -1.5f)
                {
                    spawnEnemyBullet(enemyX[i], enemyY[i] - 32.0f,
                                     enemyDir[i] * 5.0f, 1.5f, 2,
                                     eBulletActive, eBulletX, eBulletY, eBulletVX, eBulletVY, eBulletKind);
                    enemyFired[i] = true;
                }

                // Landed back in the water below the screen
                if (enemyY[i] >= enemyBaseY[i])
                {
                    enemyY[i] = enemyBaseY[i];
                    enemyVY[i] = 0.0f;
                    enemyOnGround[i] = true;
                    enemyTimer[i] = 0;
                }
            }
        }

        // 2. Check Hero Laser Whip attack against this enemy
        if (attackTimer >= 4 && attackTimer <= 13 && enemyAlive[i])
        {
            float whipCenterX = player_x + facing * 48.0f;
            if (boxesOverlap(whipCenterX, player_y - 8.0f, 78.0f, currentHeight - 8.0f,
                             enemyX[i], enemyY[i], ew, eh))
            {
                enemyAlive[i] = false;
                score += 100;
                continue;
            }
        }

        // 3. Check Enemy body collision with Hero (Hero loses life)
        if (hurtTimer == 0 && enemyAlive[i])
        {
            if (boxesOverlap(player_x, player_y, PLAYER_HALF_WIDTH * 2.0f, currentHeight,
                             enemyX[i], enemyY[i], ew, eh))
            {
                playerLife -= 20;
                if (playerLife < 0) playerLife = 0;
                hurtTimer = 60;
                velocityY = -7.0f;
            }
        }
    }

    // 4. Update Hero's .44 Magnum bullets and check hits against enemies
    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
    {
        if (!pBulletActive[b])
            continue;

        pBulletX[b] += pBulletVX[b];

        int col = static_cast<int>(floor(pBulletX[b] / cell_size));
        int row = static_cast<int>(floor(pBulletY[b] / cell_size));
        if (pBulletX[b] < 0.0f || pBulletX[b] > screen_x || isSolid(lvl, row, col))
        {
            pBulletActive[b] = false;
            continue;
        }

        for (int i = 0; i < enemyCount; i++)
        {
            if (!enemyAlive[i])
                continue;

            float ew = 40.0f, eh = 50.0f;
            getEnemySize(enemyType[i], ew, eh);
            if (boxesOverlap(pBulletX[b], pBulletY[b] + 8.0f, 20.0f, 16.0f,
                             enemyX[i], enemyY[i], ew, eh))
            {
                enemyAlive[i] = false;
                pBulletActive[b] = false;
                score += 100;
                break;
            }
        }
    }

    // 5. Update Enemy projectiles (Green Shooter bolts & Fish fireballs) vs Hero
    for (int b = 0; b < MAX_ENEMY_BULLETS; b++)
    {
        if (!eBulletActive[b])
            continue;

        eBulletX[b] += eBulletVX[b];
        eBulletY[b] += eBulletVY[b];

        int col = static_cast<int>(floor(eBulletX[b] / cell_size));
        int row = static_cast<int>(floor(eBulletY[b] / cell_size));
        if (eBulletX[b] < -20.0f || eBulletX[b] > screen_x + 20.0f ||
            eBulletY[b] < -20.0f || eBulletY[b] > screen_y + 20.0f ||
            (eBulletKind[b] == 1 && isSolid(lvl, row, col)))
        {
            eBulletActive[b] = false;
            continue;
        }

        if (hurtTimer == 0)
        {
            if (boxesOverlap(player_x, player_y, PLAYER_HALF_WIDTH * 2.0f, currentHeight,
                             eBulletX[b], eBulletY[b] + 10.0f, 22.0f, 22.0f))
            {
                playerLife -= 15;
                if (playerLife < 0) playerLife = 0;
                hurtTimer = 60;
                eBulletActive[b] = false;
            }
        }
    }
}

// Draws all alive enemies and active projectiles on the screen.
void drawEnemiesAndBullets(RenderWindow& window,
                           int enemyCount, int enemyType[], float enemyX[], float enemyY[],
                           float enemyVY[], int enemyDir[], bool enemyAlive[],
                           bool enemyOnGround[], int enemyTimer[],
                           Sprite& crawler1, Sprite& crawler2,
                           Sprite& jumper1, Sprite& jumper2,
                           Sprite& insect1, Sprite& insect2,
                           Sprite& leopard1, Sprite& leopard2, Sprite& leopard3,
                           Sprite& shooter1, Sprite& shooter2,
                           Sprite& warrior1, Sprite& warrior2,
                           Sprite& fish1, Sprite& fish2, Sprite& fish3,
                           bool eBulletActive[], float eBulletX[], float eBulletY[], int eBulletKind[],
                           Sprite& shooterBoltSprite, Sprite& fishFireballSprite,
                           bool pBulletActive[], float pBulletX[], float pBulletY[], float pBulletVX[],
                           Sprite& playerBulletSprite)
{
    for (int i = 0; i < enemyCount; i++)
    {
        if (!enemyAlive[i])
            continue;

        Vector2f pos(enemyX[i], enemyY[i]);
        int frame = (enemyTimer[i] / 10) % 2;

        if (enemyType[i] == ENEMY_SPIKED_CRAWLER)
        {
            Sprite& sp = (frame == 0) ? crawler1 : crawler2;
            sp.setPosition(pos);
            sp.setScale(2.5f * enemyDir[i], 2.5f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_BLUE_JUMPER)
        {
            Sprite& sp = enemyOnGround[i] ? jumper2 : jumper1;
            sp.setPosition(pos);
            sp.setScale(2.8f * enemyDir[i], 2.8f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_FLYING_INSECT)
        {
            int wingFrame = (enemyTimer[i] / 6) % 2;
            Sprite& sp = (wingFrame == 0) ? insect1 : insect2;
            sp.setPosition(pos);
            sp.setScale(2.5f * enemyDir[i], 2.5f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_LEOPARD)
        {
            Sprite& sp = (!enemyOnGround[i]) ? leopard3 : ((frame == 0) ? leopard1 : leopard2);
            sp.setPosition(pos);
            sp.setScale(2.6f * enemyDir[i], 2.6f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_GREEN_SHOOTER)
        {
            Sprite& sp = (enemyTimer[i] > 75) ? shooter2 : shooter1;
            sp.setPosition(pos);
            sp.setScale(-2.8f * enemyDir[i], 2.8f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_TRIBAL_WARRIOR)
        {
            Sprite& sp = (frame == 0) ? warrior1 : warrior2;
            sp.setPosition(pos);
            sp.setScale(2.8f * enemyDir[i], 2.8f);
            window.draw(sp);
        }
        else if (enemyType[i] == ENEMY_LEAPING_FISH)
        {
            Sprite* sp = &fish1;
            if (enemyVY[i] > 2.0f)
                sp = &fish3;
            else if (enemyVY[i] > -4.0f)
                sp = &fish2;

            sp->setPosition(pos);
            sp->setScale(-2.5f * enemyDir[i], 2.5f);
            window.draw(*sp);
        }
    }

    for (int b = 0; b < MAX_ENEMY_BULLETS; b++)
    {
        if (!eBulletActive[b])
            continue;

        if (eBulletKind[b] == 1)
        {
            shooterBoltSprite.setPosition(eBulletX[b], eBulletY[b]);
            window.draw(shooterBoltSprite);
        }
        else
        {
            fishFireballSprite.setPosition(eBulletX[b], eBulletY[b]);
            window.draw(fishFireballSprite);
        }
    }

    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
    {
        if (!pBulletActive[b])
            continue;

        int bDir = (pBulletVX[b] >= 0.0f) ? 1 : -1;
        playerBulletSprite.setPosition(pBulletX[b], pBulletY[b]);
        playerBulletSprite.setScale(3.0f * bDir, 3.0f);
        window.draw(playerBulletSprite);
    }
}

//main function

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
        cout << "Error: Could not load Data/block2.jpg" << endl;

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

    // Scale the ladder picture to exactly one cell
    Vector2u ladderSize = ladderTexture.getSize();
    if (ladderSize.x > 0 && ladderSize.y > 0)
    {
        ladderSprite.setScale(
            static_cast<float>(cell_size) / ladderSize.x,
            static_cast<float>(cell_size) / ladderSize.y
        );
    }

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
    Sprite PlayerSprite8;   // ladder climb frame 1
    Sprite PlayerSprite9;   // ladder climb frame 2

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

    // TODO: replace these two rectangles with your real ladder-climbing sprites.
    // (They are placeholders, currently copies of the standing sprite.)
    // Keep setOrigin(width / 2, height) so the feet stay at player_y.
    PlayerSprite8.setTexture(PlayerTexture);
    PlayerSprite8.setTextureRect(IntRect(11, 535, 16, 36));
    PlayerSprite8.setOrigin(8, 33);

    PlayerSprite9.setTexture(PlayerTexture);
    PlayerSprite9.setTextureRect(IntRect(40, 535, 16, 36));
    PlayerSprite9.setOrigin(8, 33);

    // Player attack sprites (Laser Whip 4 frames + .44 Magnum shoot + bullet)
    Sprite PlayerWhip1;
    Sprite PlayerWhip2;
    Sprite PlayerWhip3;
    Sprite PlayerWhip4;
    Sprite PlayerShootSprite;
    Sprite PlayerBulletSprite;

    PlayerWhip1.setTexture(PlayerTexture);
    PlayerWhip1.setTextureRect(IntRect(46, 124, 30, 33));
    PlayerWhip1.setOrigin(22, 33);

    PlayerWhip2.setTexture(PlayerTexture);
    PlayerWhip2.setTextureRect(IntRect(84, 116, 29, 41));
    PlayerWhip2.setOrigin(21, 41);

    PlayerWhip3.setTexture(PlayerTexture);
    PlayerWhip3.setTextureRect(IntRect(128, 114, 27, 43));
    PlayerWhip3.setOrigin(12, 43);

    PlayerWhip4.setTexture(PlayerTexture);
    PlayerWhip4.setTextureRect(IntRect(165, 124, 32, 33));
    PlayerWhip4.setOrigin(13, 33);

    PlayerShootSprite.setTexture(PlayerTexture);
    PlayerShootSprite.setTextureRect(IntRect(46, 305, 21, 33));
    PlayerShootSprite.setOrigin(13, 33);

    PlayerBulletSprite.setTexture(PlayerTexture);
    PlayerBulletSprite.setTextureRect(IntRect(204, 315, 9, 5));
    PlayerBulletSprite.setOrigin(4, 2);

    // ---------------- ENEMY & HUD TEXTURES ----------------

    Texture enemyTexLightBlue, enemyTexPurple, enemyTexOrange, enemyTexGreen, enemyTexRed;
    if (!enemyTexLightBlue.loadFromFile("Assets/Sprites/2_lightblue.png") ||
        !enemyTexPurple.loadFromFile("Assets/Sprites/2_purple.png") ||
        !enemyTexOrange.loadFromFile("Assets/Sprites/2_orange.png") ||
        !enemyTexGreen.loadFromFile("Assets/Sprites/2_green.png") ||
        !enemyTexRed.loadFromFile("Assets/Sprites/2_red.png"))
    {
        cout << "Error: Could not load enemy sprite sheets from Assets/Sprites/" << endl;
        lvlMusic.stop();
        for (int i = 0; i < height; i++) delete[] lvl[i];
        delete[] lvl;
        return 1;
    }

    // 1. Spiked Crawler (2 frames)
    Sprite crawler1, crawler2;
    crawler1.setTexture(enemyTexLightBlue);
    crawler1.setTextureRect(IntRect(0, 479, 27, 25));
    crawler1.setOrigin(13, 25);
    crawler2.setTexture(enemyTexLightBlue);
    crawler2.setTextureRect(IntRect(27, 479, 26, 25));
    crawler2.setOrigin(13, 25);

    // 2. Blue Jumping Enemy (2 frames)
    Sprite jumper1, jumper2;
    jumper1.setTexture(enemyTexPurple);
    jumper1.setTextureRect(IntRect(81, 480, 15, 32));
    jumper1.setOrigin(7, 32);
    jumper2.setTexture(enemyTexPurple);
    jumper2.setTextureRect(IntRect(96, 483, 15, 29));
    jumper2.setOrigin(7, 29);

    // 3. Flying Insect (2 frames)
    Sprite insect1, insect2;
    insect1.setTexture(enemyTexPurple);
    insect1.setTextureRect(IntRect(53, 479, 28, 17));
    insect1.setOrigin(14, 17);
    insect2.setTexture(enemyTexPurple);
    insect2.setTextureRect(IntRect(56, 496, 25, 16));
    insect2.setOrigin(12, 16);

    // 4. Leopard (2 run frames + 1 leap frame)
    Sprite leopard1, leopard2, leopard3;
    leopard1.setTexture(enemyTexOrange);
    leopard1.setTextureRect(IntRect(0, 464, 27, 16));
    leopard1.setOrigin(13, 16);
    leopard2.setTexture(enemyTexOrange);
    leopard2.setTextureRect(IntRect(27, 464, 27, 16));
    leopard2.setOrigin(13, 16);
    leopard3.setTexture(enemyTexOrange);
    leopard3.setTextureRect(IntRect(16, 448, 35, 16));
    leopard3.setOrigin(17, 16);

    // 5. Green Shooter (2 frames + bolt projectile)
    Sprite shooter1, shooter2, shooterBoltSprite;
    shooter1.setTexture(enemyTexGreen);
    shooter1.setTextureRect(IntRect(1, 416, 14, 32));
    shooter1.setOrigin(7, 32);
    shooter2.setTexture(enemyTexGreen);
    shooter2.setTextureRect(IntRect(18, 417, 19, 31));
    shooter2.setOrigin(9, 31);
    shooterBoltSprite.setTexture(enemyTexGreen);
    shooterBoltSprite.setTextureRect(IntRect(39, 402, 10, 12));
    shooterBoltSprite.setOrigin(5, 6);
    shooterBoltSprite.setScale(2.4f, 2.4f);

    // 6. Tribal Warrior (2 frames)
    Sprite warrior1, warrior2;
    warrior1.setTexture(enemyTexOrange);
    warrior1.setTextureRect(IntRect(97, 449, 15, 31));
    warrior1.setOrigin(7, 31);
    warrior2.setTexture(enemyTexOrange);
    warrior2.setTextureRect(IntRect(112, 449, 15, 31));
    warrior2.setOrigin(7, 31);

    // 7. Leaping Fish (3 frames + fireball)
    Sprite fish1, fish2, fish3, fishFireballSprite;
    fish1.setTexture(enemyTexPurple);
    fish1.setTextureRect(IntRect(0, 320, 16, 24));
    fish1.setOrigin(8, 30);
    fish2.setTexture(enemyTexPurple);
    fish2.setTextureRect(IntRect(32, 320, 24, 16));
    fish2.setOrigin(10, 29);
    fish3.setTexture(enemyTexPurple);
    fish3.setTextureRect(IntRect(56, 320, 24, 16));
    fish3.setOrigin(12, 21);
    fishFireballSprite.setTexture(enemyTexOrange);
    fishFireballSprite.setTextureRect(IntRect(38, 384, 11, 14));
    fishFireballSprite.setOrigin(5, 7);
    fishFireballSprite.setScale(2.4f, 2.4f);

    // Health bar block sprite (always works without needing external font files)
    Sprite lifeBlockSprite;
    lifeBlockSprite.setTexture(enemyTexRed);
    lifeBlockSprite.setTextureRect(IntRect(117, 31, 4, 4));
    lifeBlockSprite.setScale(5.5f, 4.5f);

    // Optional text HUD (loads system font if available)
    Font hudFont;
    bool fontLoaded = false;
    if (hudFont.loadFromFile("Data/font.ttf") ||
        hudFont.loadFromFile("C:/Windows/Fonts/arial.ttf") ||
        hudFont.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
    {
        fontLoaded = true;
    }

    Text hudText;
    Text gameOverText;
    if (fontLoaded)
    {
        hudText.setFont(hudFont);
        hudText.setCharacterSize(22);
        hudText.setFillColor(Color::White);
        hudText.setPosition(20.0f, 48.0f);

        gameOverText.setFont(hudFont);
        gameOverText.setCharacterSize(38);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setPosition(290.0f, 380.0f);
        gameOverText.setString("GAME OVER - Press R to Restart");
    }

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

    // Ladder variables
    bool onLadder = false;
    const float climbSpeed = 3.0f;
    bool bossRoom = false;     // true = the black "final boss" screen
    int ladderLock = 0;   // frames during which the ladder can't be re-grabbed after a jump

    int facing = 1;       // 1 = right, -1 = left
    int current = 1;      // Current player sprite
    int step = 0;

    // Hero Life & Attack variables
    int playerLife = 100;
    int hurtTimer = 0;
    int attackTimer = 0;
    int shootTimer = 0;
    int score = 0;
    bool gameOver = false;

    // Enemy & Projectile arrays
    int enemyCount = 0;
    int enemyType[MAX_ENEMIES];
    float enemyX[MAX_ENEMIES];
    float enemyY[MAX_ENEMIES];
    float enemyBaseY[MAX_ENEMIES];
    float enemyVX[MAX_ENEMIES];
    float enemyVY[MAX_ENEMIES];
    int enemyDir[MAX_ENEMIES];
    bool enemyAlive[MAX_ENEMIES];
    bool enemyOnGround[MAX_ENEMIES];
    bool enemyFired[MAX_ENEMIES];
    int enemyTimer[MAX_ENEMIES];

    bool eBulletActive[MAX_ENEMY_BULLETS];
    float eBulletX[MAX_ENEMY_BULLETS];
    float eBulletY[MAX_ENEMY_BULLETS];
    float eBulletVX[MAX_ENEMY_BULLETS];
    float eBulletVY[MAX_ENEMY_BULLETS];
    int eBulletKind[MAX_ENEMY_BULLETS];

    bool pBulletActive[MAX_PLAYER_BULLETS];
    float pBulletX[MAX_PLAYER_BULLETS];
    float pBulletY[MAX_PLAYER_BULLETS];
    float pBulletVX[MAX_PLAYER_BULLETS];

    loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                       enemyType, enemyX, enemyY, enemyBaseY,
                       enemyVX, enemyVY, enemyDir, enemyAlive,
                       enemyOnGround, enemyFired, enemyTimer, enemyCount,
                       eBulletActive, pBulletActive);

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

                // Restart game when Game Over
                if (gameOver && event.key.code == Keyboard::R)
                {
                    playerLife = 100;
                    hurtTimer = 0;
                    attackTimer = 0;
                    shootTimer = 0;
                    score = 0;
                    gameOver = false;
                    bossRoom = false;
                    currentRoom = 0;
                    onLadder = false;
                    velocityY = 0.0f;
                    loadRoom(lvl, currentLevel, currentRoom, false);
                    bgSprite.setTextureRect(IntRect(0, 0, roomW, imgH));
                    player_x = 100.0f;
                    player_y = findStartY(lvl, player_x) - 4.0f;
                    loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                       enemyType, enemyX, enemyY, enemyBaseY,
                                       enemyVX, enemyVY, enemyDir, enemyAlive,
                                       enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                       eBulletActive, pBulletActive);
                }

                if (!gameOver)
                {
                    // Jump from the ground: Up or Z
                    if ((event.key.code == Keyboard::Up || event.key.code == Keyboard::Z) &&
                        onGround && !sitting && !onLadder)
                    {
                        velocityY = -jumpStrength;
                        onGround = false;
                        jumping = true;
                        current = 6;
                    }
                    // Jump off a ladder: Z
                    else if (event.key.code == Keyboard::Z && onLadder)
                    {
                        onLadder = false;
                        velocityY = -jumpStrength;
                        onGround = false;
                        jumping = true;
                        current = 6;
                        ladderLock = 15;   // stops Up/Down from re-grabbing the ladder instantly
                    }

                    // Laser Whip attack: X or Space
                    if ((event.key.code == Keyboard::X || event.key.code == Keyboard::Space) &&
                        attackTimer == 0 && !onLadder)
                    {
                        attackTimer = 16;
                    }

                    // .44 Magnum shot: F or C
                    if ((event.key.code == Keyboard::F || event.key.code == Keyboard::C) &&
                        shootTimer == 0 && !onLadder)
                    {
                        for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
                        {
                            if (!pBulletActive[b])
                            {
                                pBulletActive[b] = true;
                                pBulletX[b] = player_x + facing * 26.0f;
                                pBulletY[b] = player_y - (sitting ? 32.0f : 56.0f);
                                pBulletVX[b] = facing * 12.0f;
                                shootTimer = 15;
                                break;
                            }
                        }
                    }
                }
            }
        }

        if (!gameOver)
        {
            if (player_y - PLAYER_HALF_WIDTH > screen_y && !onLadder)
            {
                playerLife = 0;
                gameOver = true;
            }

            if (hurtTimer > 0) hurtTimer--;
            if (attackTimer > 0) attackTimer--;
            if (shootTimer > 0) shootTimer--;
        }
        
        if (!gameOver)
        {
            // ---------------- INPUT ----------------

            bool moving = false;

            int lc = ladderColumn(lvl, player_x, player_y, PLAYER_HEIGHT);

            sitting = Keyboard::isKeyPressed(Keyboard::Down) && onGround
                      && !onLadder && lc == -1;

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

            // ---------------- LADDER: GRAB, CLIMB, RELEASE ----------------

            // Is the player's body (just above the feet) inside a ladder cell?
            bool bodyOnLadder = isLadder(
                lvl,
                (int)floor((player_y - 1.0f) / cell_size),
                (int)floor(player_x / cell_size)
            );

            bool pressUp = Keyboard::isKeyPressed(Keyboard::Up);
            bool pressDown = Keyboard::isKeyPressed(Keyboard::Down);
            if (ladderLock > 0) ladderLock--;

            // Down grabs from the top of a ladder; Up only grabs if the body is
            // already on the ladder (so you can still jump from a ladder top).
            if (!onLadder && lc != -1 && ladderLock == 0 &&
                ((pressUp && bodyOnLadder) || pressDown))
            {
                onLadder = true;
                onGround = false;
                velocityY = 0;
                player_x = lc * cell_size + cell_size / 2.0f;   // snap to ladder centre
            }

            if (onLadder)
            {
                if (lc == -1)
                {
                    onLadder = false;                           // climbed past the end
                }
                else
                {
                    if (pressUp)   player_y -= climbSpeed;
                    if (pressDown) player_y += climbSpeed;

                    if (pressUp || pressDown)
                        current = 8 + (int(player_y) / 12) % 2; // ladder sprites
                    else
                        current = 8;
                }
            }

            // Went completely down the bottom of the ladder -> boss room
            if (onLadder && !bossRoom && player_y > screen_y + 20.0f)
            {
                bossRoom = true;
                loadRoom(lvl, currentLevel, 0, true);
                loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                   enemyType, enemyX, enemyY, enemyBaseY,
                                   enemyVX, enemyVY, enemyDir, enemyAlive,
                                   enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                   eBulletActive, pBulletActive);
                player_y = 10.0f;      // appear at the top, still on the ladder
            }
            // Climbed back up out of the boss room -> previous screen
            else if (onLadder && bossRoom && player_y < 0.0f)
            {
                bossRoom = false;
                loadRoom(lvl, currentLevel, currentRoom, false);
                loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                   enemyType, enemyX, enemyY, enemyBaseY,
                                   enemyVX, enemyVY, enemyDir, enemyAlive,
                                   enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                   eBulletActive, pBulletActive);
                player_y = screen_y + 10.0f;   // come back up from the bottom
            }

            // ---------------- HORIZONTAL MOVEMENT ----------------

            if (moving && !onLadder)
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

            if (!onLadder)
            {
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
            }

            jumping = !onGround && !onLadder;

            // ---------------- ANIMATION STATE ----------------

            if (!onLadder)
            {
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
            }

            // Screen flipping is disabled inside the boss room
            if (!bossRoom)
            {
                // Player reaches RIGHT edge -> Instant switch to next screen
                if (player_x + PLAYER_HALF_WIDTH >= screen_x)
                {
                    if (currentRoom < roomSize - 1)
                    {
                        currentRoom++;
                        bgSprite.setTextureRect(IntRect(currentRoom * roomW, 0, roomW, imgH));
                        loadRoom(lvl, currentLevel, currentRoom);
                        loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                           enemyType, enemyX, enemyY, enemyBaseY,
                                           enemyVX, enemyVY, enemyDir, enemyAlive,
                                           enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                           eBulletActive, pBulletActive);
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
                        loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                           enemyType, enemyX, enemyY, enemyBaseY,
                                           enemyVX, enemyVY, enemyDir, enemyAlive,
                                           enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                           eBulletActive, pBulletActive);
                        player_x = screen_x - PLAYER_HALF_WIDTH - 5.f; // Appear immediately on the right side
                    }
                    else
                    {
                        player_x = PLAYER_HALF_WIDTH; // Stop at the start of Room 1
                    }
                }
            }
            // Normal Screens flip; the boss room wraps
            else
            {
                // Boss room: wrap around the same screen
                if (player_x + PLAYER_HALF_WIDTH >= screen_x)
                    player_x = PLAYER_HALF_WIDTH + 5.f;
                else if (player_x - PLAYER_HALF_WIDTH <= 0.f)
                    player_x = screen_x - PLAYER_HALF_WIDTH - 5.f;
            }

            // ---------------- ENEMIES & COLLISIONS ----------------

            updateEnemiesAndCombat(lvl, player_x, player_y,
                                   velocityY, currentHeight, facing,
                                   playerLife, hurtTimer, score,
                                   attackTimer,
                                   enemyCount, enemyType, enemyX, enemyY,
                                   enemyBaseY, enemyVX, enemyVY,
                                   enemyDir, enemyAlive, enemyOnGround,
                                   enemyFired, enemyTimer,
                                   eBulletActive, eBulletX, eBulletY,
                                   eBulletVX, eBulletVY, eBulletKind,
                                   pBulletActive, pBulletX, pBulletY, pBulletVX);

            if (playerLife <= 0)
                gameOver = true;
        }

        // ---------------- DRAW ----------------

        window.clear();

        display_level(window, lvl, bgSprite , blockSprite, ladderSprite, bossRoom);

        drawEnemiesAndBullets(window,
                              enemyCount, enemyType, enemyX, enemyY,
                              enemyVY, enemyDir, enemyAlive,
                              enemyOnGround, enemyTimer,
                              crawler1, crawler2,
                              jumper1, jumper2,
                              insect1, insect2,
                              leopard1, leopard2, leopard3,
                              shooter1, shooter2,
                              warrior1, warrior2,
                              fish1, fish2, fish3,
                              eBulletActive, eBulletX, eBulletY, eBulletKind,
                              shooterBoltSprite, fishFireballSprite,
                              pBulletActive, pBulletX, pBulletY, pBulletVX,
                              PlayerBulletSprite);

        Vector2f position(player_x, player_y);
        Vector2f scale(3.0f * facing, 3.0f);

        // Blink player briefly while hurt
        if (hurtTimer == 0 || (hurtTimer / 4) % 2 == 0)
        {
            if (attackTimer > 0)
            {
                if (attackTimer > 12)
                {
                    PlayerWhip1.setPosition(position);
                    PlayerWhip1.setScale(scale);
                    window.draw(PlayerWhip1);
                }
                else if (attackTimer > 8)
                {
                    PlayerWhip2.setPosition(position);
                    PlayerWhip2.setScale(scale);
                    window.draw(PlayerWhip2);
                }
                else if (attackTimer > 4)
                {
                    PlayerWhip3.setPosition(position);
                    PlayerWhip3.setScale(scale);
                    window.draw(PlayerWhip3);
                }
                else
                {
                    PlayerWhip4.setPosition(position);
                    PlayerWhip4.setScale(scale);
                    window.draw(PlayerWhip4);
                }
            }
            else if (shootTimer > 8)
            {
                PlayerShootSprite.setPosition(position);
                PlayerShootSprite.setScale(scale);
                window.draw(PlayerShootSprite);
            }
            else
            {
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

                PlayerSprite8.setPosition(position);
                PlayerSprite8.setScale(scale);

                PlayerSprite9.setPosition(position);
                PlayerSprite9.setScale(scale);

                if (current == 1) window.draw(PlayerSprite1);
                if (current == 2) window.draw(PlayerSprite2);
                if (current == 3) window.draw(PlayerSprite3);
                if (current == 4) window.draw(PlayerSprite4);
                if (current == 5) window.draw(PlayerSprite5);
                if (current == 6) window.draw(PlayerSprite6);
                if (current == 7) window.draw(PlayerSprite7);
                if (current == 8) window.draw(PlayerSprite8);
                if (current == 9) window.draw(PlayerSprite9);
            }
        }

        // Draw Hero Life Bar (10 blocks = 100 life)
        int lifeBlocks = (playerLife + 9) / 10;
        for (int b = 0; b < lifeBlocks; b++)
        {
            lifeBlockSprite.setPosition(20.0f + b * 26.0f, 20.0f);
            window.draw(lifeBlockSprite);
        }

        if (fontLoaded)
        {
            hudText.setString("LIFE: " + to_string(playerLife) +
                              "   SCORE: " + to_string(score) +
                              "   SCREEN: " + to_string(currentRoom + 1) +
                              "   [X/Space: Whip | F: Shoot]");
            window.draw(hudText);

            if (gameOver)
                window.draw(gameOverText);
        }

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