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
            }
        }
       if (player_y - PLAYER_HALF_WIDTH > screen_y && !onLadder){
         window.close();   //outside gravity end
       }
        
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
            player_y = 10.0f;      // appear at the top, still on the ladder
        }
        // Climbed back up out of the boss room -> previous screen
        else if (onLadder && bossRoom && player_y < 0.0f)
        {
            bossRoom = false;
            loadRoom(lvl, currentLevel, currentRoom, false);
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
        }
               //Normal Screens flip; the boss room wraps
        else
        {
            // Boss room: wrap around the same screen
            if (player_x + PLAYER_HALF_WIDTH >= screen_x)
                player_x = PLAYER_HALF_WIDTH + 5.f;
            else if (player_x - PLAYER_HALF_WIDTH <= 0.f)
                player_x = screen_x - PLAYER_HALF_WIDTH - 5.f;
        }

        // ---------------- DRAW ----------------

        window.clear();

        display_level(window, lvl, bgSprite , blockSprite, ladderSprite, bossRoom);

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