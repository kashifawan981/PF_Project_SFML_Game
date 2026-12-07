#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;
int level3Lap = 0;   // 0 = first lap of level 3, 2 total

const int screen_x = 1152;
const int screen_y = 896;
    
const int cell_size = 64;
const int height = 14;
const int width = 18;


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

// roomCount(), backgroundFile() and loadRoom().

// LEvel 1
const char level1Maps[6][height][width + 1] =
{
    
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

// LEVEL 2 (6 screens, the 6th has the ladder to the boss)
const char level2Maps[6][height][width + 1] =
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
        ".....####.........",
        "..............####",
        "..................",
        "###############...",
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
        "...............###",
        "..................",
        "..########........",
        "##########........",
        "..........#.$#####",
        "............$.....",
        "............$.....",
    },
    // ---- Screen 4 ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        ".###..........$###",
        "..............$...",
        "...........##.$...",
        "..............$...",
        "..............$##.",
        "..........########",
        ".......##.........",
        "#####..........###",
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
        "#####.............",
        "......##########..",
        "..................",
        "..................",
        "..................",
        "######$...........",
        "......$..#########",
    },
    // ---- Screen 6 (ladder down to the boss) ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "##################",
        "##################",
        "..................",
        "..................",
        "..................",
        "..................",
        ".......$##########",
        ".......$..........",
        "######.$..........",
    },
};

// LEVEL 3 (6 screens, the 6th has the ladder to the boss)
const char level3Maps[6][height][width + 1] =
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
        "#########..#..####",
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
        ".....########$....",
        ".............$....",
        "..#..........$....",
        "......##.....$....",
        "####......########",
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
        "..........####....",
        "..................",
        "......##..........",
        "..................",
        "####$.####..######",
        "....$.............",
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
        "..............$###",
        "..............$...",
        "..............$...",
        "..###......###$...",
        "..................",
        "##################",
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
        "####.............#",
        "......#.......##..",
        "..................",
        "..........##......",
        "..................",
        "########$.....####",
        "........$.........",
    },
    // ---- Screen 6 (ladder down to the boss) ----
    {
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "..................",
        "#$................",
        ".$................",
        ".$................",
        ".###.$####...###..",
        ".....$............",
        "####.$............",
    },
};

// How many screens a level has. Each one has total of 6 level 3 has loop in it
int roomCount(int level)
{
    switch (level)
    {
        case 1: return 6;
        case 2: return 6;
        case 3: return 6;
    }
    return 1;
}

// Colour of the boss room for each level 

Color bossBackgroundColor(int level)
{
    switch (level)
    {
        case 1: return Color(0, 0, 0);       // black
        case 2: return Color(28, 14, 46);    // dark purple
        case 3: return Color(78, 112, 65);   // green
    }
    return Color(0, 0, 0);                   // anything else: black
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
void loadRoom(char lvl[height][width], int level, int room, bool boss = false)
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
                case 3: lvl[i][j] = level3Maps[room][i][j]; break;
                default: lvl[i][j] = '.'; break;
            }
        }
    }
}

 // Ladder helper function-------
bool isLadder(char lvl[height][width], int row, int col)
{
    if (row < 0 || row >= height || col < 0 || col >= width) return false;
    return lvl[row][col] == '$';
}

// Top cell of a ladder (a ladder cell with no ladder above it).
bool ladderTop(char lvl[height][width], int row, int col)
{
    return isLadder(lvl, row, col) && !isLadder(lvl, row - 1, col);
}

// Returns the ladder column the player overlaps, or -1 if none.
// Checks body rows AND the cell just below the feet (so you can climb down from the top).
int ladderColumn(char lvl[height][width], float x, float feetY, float h)
{
    int col = (int)floor(x / cell_size);
    int topRow = (int)floor((feetY - h) / cell_size);
    int botRow = (int)floor((feetY + 2.0f) / cell_size);
    for (int r = topRow; r <= botRow; r++)
        if (isLadder(lvl, r, col)) return col;
    return -1;
}


bool isSolid(char lvl[height][width], int row, int col)
{
    // Outside the map is treated as empty here.
    // Screen-edge handling will be added with the level system.
    if (row < 0 || row >= height || col < 0 || col >= width)
        return false;

    return lvl[row][col] == '#';
}

void display_level(RenderWindow& window, char lvl[height][width],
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


bool touchesSolidHorizontally(char lvl[height][width], float nextX,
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

  void player_gravity(char lvl[height][width], float& playerY, float& velocityY,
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
float findStartY(char lvl[height][width], float x)
{
    int col = static_cast<int>(x / cell_size);
    int row = 0;

    while (row < height - 1 && !isSolid(lvl, row, col))
        row++;

    return static_cast<float>(row * cell_size);
}

// Loads the background and the first screen of a level.
bool loadLevel(int level, char lvl[height][width], Texture& bgTex, Sprite& bgSprite,
               int& currentRoom, int& roomSize, int& roomW, int& imgH,
               float& scale)
{
    level3Lap = 0;   // entering level 3 always starts at lap 1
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

// ENEMY & COLLISION FUNCTIONS ----------------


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

// Gives the hitbox width and height for each of the 7 enemy types.   Phase 2 hitbox concept 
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
bool hasFloorAhead(char lvl[height][width], float x, float y, int dir, float halfW)
{
    float checkX = x + dir * (halfW + 6.0f);
    int col = static_cast<int>(floor(checkX / cell_size));
    int rowBelow = static_cast<int>(floor((y + 4.0f) / cell_size));
    return isSolid(lvl, rowBelow, col);
}

// Checks if an enemy hits a solid wall horizontally.
bool enemyHitsWall(char lvl[height][width], float nextX, float y, float halfW, float h)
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

// Fires one projectile from an enemy (Green Shooter bolt or Leaping Fish fireball). // Asked from AI to help in projectile moeed understand it first!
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
  
// Places all enemies for the current level and screen (matching Level 1 layout + all 7 enemy types). Random position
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
        if (room == 0) // Screen 1: queue #1-2 -> 2 crawlers
        {
            addEnemy(ENEMY_SPIKED_CRAWLER, 300.0f, 12.0f * cell_size, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_SPIKED_CRAWLER, 560.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 1) // Screen 2: queue #3-5 -> 2 crawlers + 1 jumper
        {
            addEnemy(ENEMY_SPIKED_CRAWLER, 450.0f, 12.0f * cell_size, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_SPIKED_CRAWLER, 700.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 830.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 2) // Screen 3: queue #6-7 -> 2 jumpers
        {
            addEnemy(ENEMY_BLUE_JUMPER, 330.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 540.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 3) // Screen 4: queue #8-10 -> 2 jumpers + 1 insect
        {
            addEnemy(ENEMY_BLUE_JUMPER, 300.0f, 13.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_BLUE_JUMPER, 640.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 900.0f, 560.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 4) // Screen 5: queue #11-12 -> 2 insects
        {
            addEnemy(ENEMY_FLYING_INSECT, 350.0f, 600.0f, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 800.0f, 540.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 5) // Screen 6: queue #13-15 -> 3 insects
        {
            addEnemy(ENEMY_FLYING_INSECT, 300.0f, 620.0f, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 650.0f, 560.0f, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_FLYING_INSECT, 950.0f, 600.0f, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
    }
         else if (level == 2)
    {
        if (room == 0) // Screen 1: 2 leopards, far apart on the full floor
        {
            addEnemy(ENEMY_LEOPARD, 640.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEOPARD, 1020.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 1) // Screen 2: 2 leopards on the floor + 1 warrior on the right platform
        {
            addEnemy(ENEMY_LEOPARD, 420.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEOPARD, 820.0f, 12.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 1000.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 2) // Screen 3: 2 leopards on the thick platform, shooter + warrior on the right ledge
        {
            addEnemy(ENEMY_LEOPARD, 360.0f, 9.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEOPARD, 590.0f, 9.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 900.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 1080.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 3) // Screen 4: leopard on the small step, leopard + shooter on the long ledge, warrior on the left floor
        {
            addEnemy(ENEMY_LEOPARD, 512.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_LEOPARD, 830.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 680.0f, 10.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 270.0f, 12.0f * cell_size, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 4) // Screen 5: 1 leopard + 3 warriors + 1 shooter
        {
            addEnemy(ENEMY_LEOPARD, 950.0f, 13.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 640.0f, 13.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 520.0f, 8.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 300.0f, 12.0f * cell_size, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 800.0f, 8.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
        else if (room == 5) // Screen 6: 1 leopard + 1 shooter on the right ledge, 2 warriors
        {
            addEnemy(ENEMY_LEOPARD, 1000.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_GREEN_SHOOTER, 1090.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 700.0f, 11.0f * cell_size, -1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            addEnemy(ENEMY_TRIBAL_WARRIOR, 300.0f, 13.0f * cell_size, 1,
                     enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
        }
    }

            else if (level == 3)
    {
        const float WATER = (float)(screen_y + 40);   // fish start below the screen

        if (level3Lap == 0)   // LAP 1
        {
            if (room == 0)
            {
                addEnemy(ENEMY_LEAPING_FISH, 640.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 300.0f, 600.0f, 1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_BLUE_JUMPER, 450.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 1)
            {
                addEnemy(ENEMY_LEOPARD, 1000.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 520.0f, 8.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 450.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 2)
            {
                addEnemy(ENEMY_LEOPARD, 1000.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 770.0f, 8.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 700.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 500.0f, 560.0f, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 3)
            {
                addEnemy(ENEMY_LEOPARD, 1050.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 400.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_BLUE_JUMPER, 650.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 800.0f, 520.0f, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 4)
            {
                addEnemy(ENEMY_LEOPARD, 1000.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_BLUE_JUMPER, 300.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 770.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 800.0f, 560.0f, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 5)
            {
                addEnemy(ENEMY_LEOPARD, 500.0f, 11.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 930.0f, 11.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 700.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
        }
        else                  // LAP 2
        {
            if (room == 0)
            {
                addEnemy(ENEMY_LEOPARD, 1020.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 830.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 400.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 1)
            {
                addEnemy(ENEMY_LEOPARD, 520.0f, 8.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 300.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_BLUE_JUMPER, 760.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 2)
            {
                addEnemy(ENEMY_LEOPARD, 1000.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 540.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 350.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 3)
            {
                addEnemy(ENEMY_LEOPARD, 800.0f, 10.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_BLUE_JUMPER, 500.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 300.0f, 600.0f, 1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 4)
            {
                addEnemy(ENEMY_LEOPARD, 1000.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_TRIBAL_WARRIOR, 350.0f, 12.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 544.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 800.0f, 560.0f, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
            else if (room == 5)
            {
                addEnemy(ENEMY_TRIBAL_WARRIOR, 930.0f, 11.0f * cell_size, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_LEAPING_FISH, 500.0f, WATER, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
                addEnemy(ENEMY_FLYING_INSECT, 900.0f, 520.0f, -1,
                         enemyType, enemyX, enemyY, enemyBaseY, enemyVX, enemyVY, enemyDir, enemyAlive, enemyOnGround, enemyFired, enemyTimer, enemyCount);
            }
        }
    }
}

// Updates movement for all 7 enemy types, projectiles, and collisions with the hero.
void updateEnemiesAndCombat(char lvl[height][width], float& player_x, float& player_y,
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

// Boss of level 1
const int   BOSS_MAX_LIFE = 30;

// The hero is drawn at 3x (about 99 px tall). The boss is drawn at 7x,
// so he is about twice as tall as the hero (about 196 px).
const float BOSS_SCALE    = 7.0f;
const float BOSS_W        = 100.0f;   // hitbox width  (screen pixels)
const float BOSS_H        = 190.0f;   // hitbox height (screen pixels)

// Boss feet always stand on the boss-room floor (row 12).
const float BOSS_GROUND_Y = 12.0f * cell_size;

// Set to false if your boss looks backwards (mirrored).
const bool  BOSS_SPRITE_FACES_RIGHT = false;

const int BOSS_WALK  = 0;   // chasing the hero
const int BOSS_THROW = 1;   // throwing the orange block
const int BOSS_LEAP  = 2;   // pouncing at the hero

// Boss sprite frames inside Data/boss1.png  -> { x, y, width, height }
const int BOSS_FRAMES = 4;
const int bossRect[BOSS_FRAMES][4] =
{
    {  10,  9, 20, 28 },   // 0 chase A
    {  38,  9, 20, 28 },   // 1 chase B
    {  65,  5, 25, 34 },   // 2 throw (arm up)
    {  95,  6, 26, 33 },   // 3 leap
};

// The orange block that the boss throws as his weapon (same sprite sheet).
const int   bossWeaponRect[4]   = { 185, 15, 85, 13 };   // x, y, width, height
const float BOSS_WEAPON_SCALE   = 2.0f;
const float BOSS_WEAPON_SPEED   = 8.0f;

// Damage to the hero
const int   BOSS_WEAPON_DAMAGE  = 30;   // orange block hit
const int   BOSS_CONTACT_DAMAGE = 20;   // touching the boss (same as normal enemies)

// The thrown orange block (only one at a time)
bool  bossWeaponActive = false;
float bossWeaponX      = 0.0f;   // bottom-centre of the block
float bossWeaponY      = 0.0f;
int   bossWeaponDir    = 1;

// Does everything for the boss in one frame: chasing, weapon, being hurt, hurting the hero.
// (Same parameters as before, so the calls in main() do not change.)
void updateBoss(char lvl[height][width], float player_x, float player_y, float currentHeight,
                int facing, int attackTimer,
                int& playerLife, int& hurtTimer, int& score,
                bool& bossActive, int& bossLife,
                float& bossX, float& bossY, float& bossVX, float& bossVY,
                int& bossDir, int& bossState, int& bossTimer,
                int& bossHitTimer, int& bossCycle,
                bool eBulletActive[], float eBulletX[], float eBulletY[],
                float eBulletVX[], float eBulletVY[], int eBulletKind[],
                bool pBulletActive[], float pBulletX[], float pBulletY[])
{
    if (!bossActive)
    {
        bossWeaponActive = false;   // no boss, no thrown block
        return;
    }

    float halfW = BOSS_W / 2.0f;
    bossTimer++;
    if (bossHitTimer > 0) bossHitTimer--;

    float distX = fabs(player_x - bossX);

    // ---------------- AI ----------------
    if (bossState == BOSS_WALK)
    {
        // Chase the hero like the other enemies: always walk toward him,
        // and speed up when he is close.
        bossDir = (player_x < bossX) ? -1 : 1;

        float speed = 2.4f;
        if (distX < 300.0f && fabs(player_y - bossY) < 130.0f)
            speed = 3.2f;

        bossX += bossDir * speed;

        if (bossTimer >= 90)
        {
            bossCycle++;
            bossTimer = 0;

            if (bossCycle % 2 == 1)
            {
                bossState = BOSS_THROW;
            }
            else
            {
                // Pounce at the hero (the jump distance matches how far he is)
                float jumpVX = distX / 48.0f;
                if (jumpVX < 3.0f) jumpVX = 3.0f;
                if (jumpVX > 8.0f) jumpVX = 8.0f;

                bossState = BOSS_LEAP;
                bossVY = -17.0f;
                bossVX = bossDir * jumpVX;
            }
        }
    }
    else if (bossState == BOSS_THROW)
    {
        bossDir = (player_x < bossX) ? -1 : 1;

        // Throw the orange block in the middle of the animation
        if (bossTimer == 30 && !bossWeaponActive)
        {
            bossWeaponActive = true;
            bossWeaponDir = bossDir;
            bossWeaponX = bossX + bossDir * 90.0f;
            bossWeaponY = bossY - 70.0f;   // chest height: duck or jump to avoid it
        }

        if (bossTimer >= 55)
        {
            bossState = BOSS_WALK;
            bossTimer = 0;
        }
    }
    else if (bossState == BOSS_LEAP)
    {
        bossX += bossVX;
        bossVY += 0.7f;
        bossY += bossVY;

        if (bossVY >= 0.0f && bossY >= BOSS_GROUND_Y)
        {
            bossY = BOSS_GROUND_Y;
            bossVY = 0.0f;
            bossVX = 0.0f;
            bossState = BOSS_WALK;
            bossTimer = 0;
        }
    }

    // Keep boss inside the screen
    if (bossX < halfW + 5.0f)             bossX = halfW + 5.0f;
    if (bossX > screen_x - halfW - 5.0f)  bossX = screen_x - halfW - 5.0f;

    // ---------------- THROWN ORANGE BLOCK ----------------
    if (bossWeaponActive)
    {
        bossWeaponX += bossWeaponDir * BOSS_WEAPON_SPEED;

        if (bossWeaponX < -150.0f || bossWeaponX > screen_x + 150.0f)
        {
            bossWeaponActive = false;
        }
        else if (hurtTimer == 0 &&
                 boxesOverlap(player_x, player_y, PLAYER_HALF_WIDTH * 2.0f, currentHeight,
                              bossWeaponX, bossWeaponY,
                              bossWeaponRect[2] * BOSS_WEAPON_SCALE,
                              bossWeaponRect[3] * BOSS_WEAPON_SCALE))
        {
            playerLife -= BOSS_WEAPON_DAMAGE;
            if (playerLife < 0) playerLife = 0;
            hurtTimer = 60;
            bossWeaponActive = false;
        }
    }

    // ---------------- HERO WHIP HITS BOSS ----------------
    if (attackTimer >= 4 && attackTimer <= 13 && bossHitTimer == 0)
    {
        float whipCenterX = player_x + facing * 48.0f;
        if (boxesOverlap(whipCenterX, player_y - 8.0f, 78.0f, currentHeight - 8.0f,
                         bossX, bossY, BOSS_W, BOSS_H))
        {
            bossLife -= 2;
            bossHitTimer = 20;
        }
    }

    // ---------------- HERO BULLETS HIT BOSS ----------------
    for (int b = 0; b < MAX_PLAYER_BULLETS; b++)
    {
        if (!pBulletActive[b])
            continue;

        if (boxesOverlap(pBulletX[b], pBulletY[b] + 8.0f, 20.0f, 16.0f,
                         bossX, bossY, BOSS_W, BOSS_H))
        {
            pBulletActive[b] = false;
            bossLife -= 1;
            bossHitTimer = 8;
        }
    }

    // ---------------- BOSS TOUCHES HERO ----------------
    if (hurtTimer == 0)
    {
        if (boxesOverlap(player_x, player_y, PLAYER_HALF_WIDTH * 2.0f, currentHeight,
                         bossX, bossY, BOSS_W, BOSS_H))
        {
            playerLife -= BOSS_CONTACT_DAMAGE;
            if (playerLife < 0) playerLife = 0;
            hurtTimer = 60;
        }
    }

    // ---------------- BOSS DEFEATED ----------------
    if (bossLife <= 0)
    {
        bossActive = false;
        bossWeaponActive = false;
        score += 1000;
    }
}

// Draws the boss, the thrown orange block and the boss life bar.
void drawBoss(RenderWindow& window, Sprite& bossSprite,
              bool bossActive, int bossLife,
              float bossX, float bossY, int bossDir,
              int bossState, int bossTimer, int bossHitTimer)
{
    if (!bossActive)
        return;

    int frame = 0;
    if (bossState == BOSS_WALK)       frame = (bossTimer / 10) % 2;
    else if (bossState == BOSS_THROW) frame = 2;
    else                              frame = 3;

    // Blink while hurt
    if (bossHitTimer == 0 || (bossHitTimer / 3) % 2 == 0)
    {
        int w = bossRect[frame][2];
        int h = bossRect[frame][3];
        bossSprite.setTextureRect(IntRect(bossRect[frame][0], bossRect[frame][1], w, h));
        bossSprite.setOrigin(w / 2.0f, static_cast<float>(h));
        bossSprite.setPosition(bossX, bossY);

        float flip = BOSS_SPRITE_FACES_RIGHT ? 1.0f : -1.0f;
        bossSprite.setScale(BOSS_SCALE * bossDir * flip, BOSS_SCALE);
        window.draw(bossSprite);
    }

    // The orange block weapon
    if (bossWeaponActive)
    {
        int w = bossWeaponRect[2];
        int h = bossWeaponRect[3];
        bossSprite.setTextureRect(IntRect(bossWeaponRect[0], bossWeaponRect[1], w, h));
        bossSprite.setOrigin(w / 2.0f, static_cast<float>(h));
        bossSprite.setPosition(bossWeaponX, bossWeaponY);
        bossSprite.setScale(BOSS_WEAPON_SCALE * bossWeaponDir, BOSS_WEAPON_SCALE);
        window.draw(bossSprite);
    }

    // Boss life bar (top right)
    RectangleShape barBack(Vector2f(300.0f, 18.0f));
    barBack.setPosition(screen_x - 390.0f, 20.0f);   // moved left, the menu button is at the corner
    barBack.setFillColor(Color(60, 0, 0));
    barBack.setOutlineColor(Color::White);
    barBack.setOutlineThickness(2.0f);
    window.draw(barBack);

    RectangleShape barFill(Vector2f(300.0f * bossLife / BOSS_MAX_LIFE, 18.0f));
    barFill.setPosition(screen_x - 390.0f, 20.0f);
    barFill.setFillColor(Color(220, 40, 40));
    window.draw(barFill);
}

// ---------------- LEVEL MENU (three-line button at the top right) ----------------
const float MENU_BTN_SIZE = 46.0f;
const float MENU_BTN_X    = screen_x - MENU_BTN_SIZE - 14.0f;
const float MENU_BTN_Y    = 14.0f;

const float MENU_PANEL_W  = 240.0f;
const float MENU_PANEL_X  = screen_x - MENU_PANEL_W - 14.0f;
const float MENU_PANEL_Y  = MENU_BTN_Y + MENU_BTN_SIZE + 8.0f;
const float MENU_ITEM_H   = 50.0f;
const float MENU_ITEM_GAP = 10.0f;
const float MENU_PADDING  = 15.0f;
const int   MENU_ITEMS    = 5;   // 0 = Resume, 1 = View Controls, 2..4 = Level 1..3

bool pointInRect(float px, float py, float x, float y, float w, float h)
{
    return px >= x && px <= x + w && py >= y && py <= y + h;
}

float menuItemX() { return MENU_PANEL_X + MENU_PADDING; }
float menuItemW() { return MENU_PANEL_W - 2.0f * MENU_PADDING; }
float menuItemY(int i) { return MENU_PANEL_Y + MENU_PADDING + i * (MENU_ITEM_H + MENU_ITEM_GAP); }
float menuPanelH()
{
    return 2.0f * MENU_PADDING + MENU_ITEMS * MENU_ITEM_H + (MENU_ITEMS - 1) * MENU_ITEM_GAP;
}

void drawLevelMenu(RenderWindow& window, bool menuOpen, int currentLevel,
                   Font& font, bool fontLoaded, float mouseX, float mouseY)
{
    const Color white(255, 255, 255);
    const Color orange(255, 140, 0);

    bool btnHover = pointInRect(mouseX, mouseY, MENU_BTN_X, MENU_BTN_Y,
                                MENU_BTN_SIZE, MENU_BTN_SIZE);
    Color accent = (btnHover || menuOpen) ? orange : white;

    RectangleShape btn(Vector2f(MENU_BTN_SIZE, MENU_BTN_SIZE));
    btn.setPosition(MENU_BTN_X, MENU_BTN_Y);
    btn.setFillColor(Color(15, 25, 60, 230));
    btn.setOutlineThickness(2.0f);
    btn.setOutlineColor(accent);
    window.draw(btn);

    for (int k = 0; k < 3; k++)
    {
        RectangleShape line(Vector2f(26.0f, 4.0f));
        line.setPosition(MENU_BTN_X + 10.0f, MENU_BTN_Y + 11.0f + k * 10.0f);
        line.setFillColor(accent);
        window.draw(line);
    }

    if (!menuOpen)
        return;

    RectangleShape panel(Vector2f(MENU_PANEL_W, menuPanelH()));
    panel.setPosition(MENU_PANEL_X, MENU_PANEL_Y);
    panel.setFillColor(Color(10, 15, 40, 235));
    panel.setOutlineThickness(2.0f);
    panel.setOutlineColor(orange);
    window.draw(panel);

    for (int i = 0; i < MENU_ITEMS; i++)
    {
        bool isLevelItem = (i >= 2);
        int level = i - 1;                 // items 2,3,4 -> levels 1,2,3
        float ix = menuItemX();
        float iy = menuItemY(i);

        bool hover = pointInRect(mouseX, mouseY, ix, iy, menuItemW(), MENU_ITEM_H);
        bool current = isLevelItem && (level == currentLevel);

        RectangleShape item(Vector2f(menuItemW(), MENU_ITEM_H));
        item.setPosition(ix, iy);
        if (current)    item.setFillColor(Color(235, 120, 20));
        else if (hover) item.setFillColor(Color(45, 100, 200));
        else            item.setFillColor(Color(25, 60, 140));
        item.setOutlineThickness(2.0f);
        item.setOutlineColor(current ? white : orange);
        window.draw(item);

        if (isLevelItem)
        {
            for (int k = 0; k < level; k++)
            {
                RectangleShape pip(Vector2f(10.0f, 10.0f));
                pip.setPosition(ix + 14.0f + k * 15.0f, iy + MENU_ITEM_H / 2.0f - 5.0f);
                pip.setFillColor(current ? white : orange);
                window.draw(pip);
            }
        }

        if (fontLoaded)
        {
            string name;
            if (i == 0)      name = "RESUME";
            else if (i == 1) name = "VIEW CONTROLS";
            else             name = "LEVEL " + to_string(level);

            Text label;
            label.setFont(font);
            label.setString(name);
            label.setCharacterSize(22);
            label.setFillColor(white);
            label.setPosition(isLevelItem ? ix + 70.0f : ix + 15.0f, iy + 12.0f);
            window.draw(label);
        }
    }
}

// Big centred panel that lists the controls.
void drawControlsPanel(RenderWindow& window, Font& font, bool fontLoaded)
{
    const float w = 620.0f;
    const float h = 520.0f;
    const float x = (screen_x - w) / 2.0f;
    const float y = (screen_y - h) / 2.0f;

    RectangleShape panel(Vector2f(w, h));
    panel.setPosition(x, y);
    panel.setFillColor(Color(10, 15, 40, 240));
    panel.setOutlineThickness(3.0f);
    panel.setOutlineColor(Color(255, 140, 0));
    window.draw(panel);

    if (!fontLoaded)
        return;

    Text t;
    t.setFont(font);
    t.setCharacterSize(26);
    t.setFillColor(Color::White);
    t.setPosition(x + 40.0f, y + 30.0f);
    t.setString(
        "CONTROLS\n\n"
        "Left / Right : Move\n"
        "Up or Z : Jump\n"
        "Down : Crouch\n"
        "Up / Down : Climb ladder\n"
        "Z (on ladder) : Jump off\n"
        "X or Space : Laser whip\n"
        "F or C : Shoot\n"
        "R : Restart (Game Over)\n"
        "Esc : Quit\n\n"
        "Click anywhere to go back"
    );
    window.draw(t);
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

        char lvl[height][width];         //static array instead of dynamic array 

    int currentLevel = 1;        // 1, 2, 3 ...
    int currentRoom = 0;
    int level3Lap; 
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
        return 1;
    }

    // ---------------- BLOCK ----------------

    Texture blockTexture;
    Sprite blockSprite;

    if (!blockTexture.loadFromFile("Data/block2.jpg"))
    {
        cout << "Error: Could not load Data/block2.jpg" << endl;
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

    // PART 2: in main(), paste right after the "Health bar block sprite" lines
//         (after lifeBlockSprite.setScale(5.5f, 4.5f);)
// ---------------------------------------------------------------------

    // ---------------- BOSS TEXTURE ----------------
    Texture bossTexture;
    Sprite bossSprite;
    if (!bossTexture.loadFromFile("Data/boss1.png"))
        cout << "Warning: Could not load Data/boss1.png" << endl;
    bossSprite.setTexture(bossTexture);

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
    int playerLives = 3;
    int hurtTimer = 0;
    int attackTimer = 0;
    int shootTimer = 0;
    int score = 0;
    bool gameOver = false;

    // PART 3: in main(), paste right after "bool gameOver = false;"
//         (the Hero Life & Attack variables block)
// ---------------------------------------------------------------------

    // Boss variables
    bool  bossActive   = false;
    int   bossLife     = BOSS_MAX_LIFE;
    float bossX        = 800.0f;
    float bossY        = 12.0f * cell_size;   // feet on the boss-room floor (row 12)
    float bossVX       = 0.0f;
    float bossVY       = 0.0f;
    int   bossDir      = -1;
    int   bossState    = BOSS_WALK;
    int   bossTimer    = 0;
    int   bossHitTimer = 0;
    int   bossCycle    = 0;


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

    // ---------------- LEVEL MENU: jump straight to a level ----------------
    bool menuOpen = false;
    bool showControls = false;
    bool paused = false;

    

    // Level 3 loop: go back to screen 1 and start the given lap
      

    // ---------------- GAME LOOP ----------------

    Event event;
    while (window.isOpen())
    {  
        
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

           // Level menu: click the button (top right), then pick an item
            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left)
            {
                float mx = static_cast<float>(event.mouseButton.x);
                float my = static_cast<float>(event.mouseButton.y);

                if (showControls)
                {
                    showControls = false;   // any click goes back to the menu
                }
                else if (pointInRect(mx, my, MENU_BTN_X, MENU_BTN_Y,
                                     MENU_BTN_SIZE, MENU_BTN_SIZE))
                {
                    menuOpen = !menuOpen;
                }
                else if (menuOpen)
                {
                    bool hitItem = false;

                    for (int i = 0; i < MENU_ITEMS; i++)
                    {
                        if (pointInRect(mx, my, menuItemX(), menuItemY(i),
                                        menuItemW(), MENU_ITEM_H))
                        {
                            hitItem = true;

                            if (i == 0)
                                menuOpen = false;        // Resume
                            else if (i == 1)
                                showControls = true;     // View Controls
                            else
{
    int newLevel = i - 1;    // Level 1, 2, 3
    showControls = false;

    if (loadLevel(newLevel, lvl, bgTex, bgSprite,
                  currentRoom, roomSize, roomW, imgH, scale))
    {
        currentLevel = newLevel;
        bossRoom = false;
        bossActive = false;
        bossLife = BOSS_MAX_LIFE;
        onLadder = false;
        onGround = true;
        velocityY = 0.0f;
        player_x = 100.0f;
        player_y = findStartY(lvl, player_x) - 4.0f;

        // Fresh start (also clears Game Over)
        playerLife = 100;
        playerLives = 3;
        hurtTimer = 0;
        attackTimer = 0;
        shootTimer = 0;
        gameOver = false;

        loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                           enemyType, enemyX, enemyY, enemyBaseY,
                           enemyVX, enemyVY, enemyDir, enemyAlive,
                           enemyOnGround, enemyFired, enemyTimer, enemyCount,
                           eBulletActive, pBulletActive);
    }
    else
    {
        cout << "Error: Could not load the level background" << endl;
    }

    menuOpen = false;
}
                            break;
                        }
                    }

                    if (!hitItem)
                        menuOpen = false;                // click outside = resume
                }
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape)
                    window.close();

                // Restart game when Game Over
                if (gameOver && event.key.code == Keyboard::R)
                {
                    level3Lap = 0;
                    playerLives = 3;
                    playerLife = 100;
                    hurtTimer = 0;
                    attackTimer = 0;
                    shootTimer = 0;
                    score = 0;
                    gameOver = false;
                    bossRoom = false;
                    bossActive = false;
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

                if (!gameOver && !paused)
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
                    paused = menuOpen || showControls;

        if (paused && lvlMusic.getStatus() == Music::Playing)
            lvlMusic.pause();
        else if (!paused && lvlMusic.getStatus() == Music::Paused)
            lvlMusic.play();
        }

        if (!gameOver && !paused)
        {
            if (player_y - PLAYER_HALF_WIDTH > screen_y && !onLadder)
            {
                playerLife = 0;
            }

            if (hurtTimer > 0) hurtTimer--;
            if (attackTimer > 0) attackTimer--;
            if (shootTimer > 0) shootTimer--;
        }
        
        if (!gameOver && !paused)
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

                        // LEVEL 3 LOOP: decoy ladders (screens 1-5) repeat the lap,
            // the real ladder (last screen) goes to lap 2, and then to the boss.
           if (onLadder && !bossRoom && currentLevel == 3 &&
                 player_y > screen_y + 20.0f &&
                (currentRoom != roomSize - 1 || level3Lap == 0))
                {
                int newLap = level3Lap;              // wrong ladder -> same lap again
                if (currentRoom == roomSize - 1)
                newLap = 1;                      // real ladder on lap 1 -> lap 2

                 level3Lap = newLap;
                currentRoom = 0;
                    bgSprite.setTextureRect(IntRect(0, 0, roomW, imgH));
                loadRoom(lvl, currentLevel, currentRoom, false);

                player_x = 100.0f;
                player_y = findStartY(lvl, player_x) - 4.0f;        
                 velocityY = 0.0f;
                 onLadder = false;
                 onGround = true;

    loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                       enemyType, enemyX, enemyY, enemyBaseY,
                       enemyVX, enemyVY, enemyDir, enemyAlive,
                       enemyOnGround, enemyFired, enemyTimer, enemyCount,
                       eBulletActive, pBulletActive);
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
                bossActive = true;
                bossLife = BOSS_MAX_LIFE;
                bossX = 800.0f;
                bossY = 12.0f * cell_size;
                bossVX = 0.0f;
                bossVY = 0.0f;
                bossDir = -1;
                bossState = BOSS_WALK;
                bossTimer = 0;
                bossHitTimer = 0;
                bossCycle = 0;

                player_y = 10.0f;      // appear at the top, still on the ladder
            }
            // Climbed back up out of the boss room -> previous screen
            else if (onLadder && bossRoom && player_y < 0.0f)
            {
                bossRoom = false;
                bossActive = false;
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
                
                 if (bossRoom)
            {
                updateBoss(lvl, player_x, player_y, currentHeight,
                           facing, attackTimer,
                           playerLife, hurtTimer, score,
                           bossActive, bossLife,
                           bossX, bossY, bossVX, bossVY,
                           bossDir, bossState, bossTimer,
                           bossHitTimer, bossCycle,
                           eBulletActive, eBulletX, eBulletY,
                           eBulletVX, eBulletVY, eBulletKind,
                           pBulletActive, pBulletX, pBulletY);
            }

            // ---------------- BOSS DEFEATED -> NEXT LEVEL ----------------
            // The boss is dead when we are in the boss room, he is no longer
            // active and his life is 0. Levels 1 -> 2 -> 3 exist for now.
            if (bossRoom && !bossActive && bossLife <= 0 && currentLevel < 3)
            {
                currentLevel++;
                bossRoom = false;

                // Loads the new background and screen 1 of the new level
                if (loadLevel(currentLevel, lvl, bgTex, bgSprite,
                              currentRoom, roomSize, roomW, imgH, scale))
                {
                    player_x = 100.0f;
                    player_y = findStartY(lvl, player_x) - 4.0f;
                    velocityY = 0.0f;
                    onLadder = false;
                    onGround = true;

                    loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                       enemyType, enemyX, enemyY, enemyBaseY,
                                       enemyVX, enemyVY, enemyDir, enemyAlive,
                                       enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                       eBulletActive, pBulletActive);
                }
                else
                {
                    cout << "Error: Could not load " << backgroundFile(currentLevel) << endl;
                    window.close();
                }

                bossLife = BOSS_MAX_LIFE;   // so this block runs only once
            }

                  // 3 lives of the player 
            if (playerLife <= 0)
            {
                playerLives--;

                if (playerLives > 0)
                {
                    // Respawn at the start of the current screen
                    playerLife = 100;
                    hurtTimer = 90;              // blinking safety time after respawn
                    attackTimer = 0;
                    shootTimer = 0;
                    onLadder = false;
                    onGround = true;
                    velocityY = 0.0f;
                    player_x = 100.0f;
                    player_y = findStartY(lvl, player_x) - 4.0f;
                    bossWeaponActive = false;

                    // Resets enemies and clears all bullets so nothing kills you instantly
                    loadEnemiesForRoom(currentLevel, currentRoom, bossRoom,
                                       enemyType, enemyX, enemyY, enemyBaseY,
                                       enemyVX, enemyVY, enemyDir, enemyAlive,
                                       enemyOnGround, enemyFired, enemyTimer, enemyCount,
                                       eBulletActive, pBulletActive);
                }
                else
                {
                    gameOver = true;
                }
            }
                
        }

        // ---------------- DRAW ----------------

        // In the boss room the screen colour comes from bossBackgroundColor()
        if (bossRoom)
            window.clear(bossBackgroundColor(currentLevel));
        else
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
                        
                         drawBoss(window, bossSprite,
                         bossActive, bossLife,
                         bossX, bossY, bossDir,
                         bossState, bossTimer, bossHitTimer);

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
                 string lapText = "";
            if (currentLevel == 3)
                lapText = "   LAP: " + to_string(level3Lap + 1) + "/2";

            hudText.setString("LIVES: " + to_string(playerLives) +
                              "   LIFE: " + to_string(playerLife) +
                              "   SCORE: " + to_string(score) +
                              "   SCREEN: " + to_string(currentRoom + 1) + lapText);

            window.draw(hudText);
        
            if (gameOver)
                window.draw(gameOverText);
        }

        // Level menu button (drawn last so it is on top)
        Vector2i mousePos = Mouse::getPosition(window);
        drawLevelMenu(window, menuOpen, currentLevel, hudFont, fontLoaded,
                      static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                if (showControls)
            drawControlsPanel(window, hudFont, fontLoaded);

        window.display();
    }

    // ---------------- CLEANUP ----------------

    lvlMusic.stop();

    return 0;
}