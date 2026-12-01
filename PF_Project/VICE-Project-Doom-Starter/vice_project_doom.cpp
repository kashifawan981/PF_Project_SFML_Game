#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

int screen_x = 1136;   // Global variable...
int screen_y = 896;

void display_level(RenderWindow& window, char**lvl, Texture& bgTex,Sprite& bgSprite,Texture& blockTexture,Sprite& blockSprite, const int height, const int width, const int cell_size)
{
	window.draw(bgSprite);

	for (int i = 0; i < height; i += 1)
	{
		for (int j = 0; j < width; j += 1)
		{

			if (lvl[i][j] == '#')
			{
				blockSprite.setPosition(j * cell_size, i * cell_size);
				window.draw(blockSprite);
			}
		}
	}

}

void player_gravity(char** lvl, float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth)
{
	offset_y = player_y;

	offset_y += velocityY;

	char bottom_left_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x ) / cell_size];
	char bottom_right_down = lvl[(int)(offset_y  + Pheight) / cell_size][(int)(player_x + Pwidth) / cell_size];
	char bottom_mid_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x + Pwidth / 2) / cell_size];

	if (bottom_left_down == '#' || bottom_mid_down == '#' || bottom_right_down == '#')
	{
		onGround = true;
	}
	else
	{
		player_y = offset_y;
		onGround = false;
	}

	if (!onGround)
	{
		velocityY += gravity;
		if (velocityY >= terminal_Velocity) velocityY = terminal_Velocity;
	}

	else
	{
		velocityY = 0;
	}
}


int main()
{	
	// cout << "here";

	RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom Game", Style::Resize);
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(60);

	//level specifics
	const int cell_size = 64;
	const int height = 14;
	const int width = 18;
	char** lvl;

	//level and background textures and sprites
	Texture bgTex;
	Sprite bgSprite;
	Texture blockTexture;
	Sprite blockSprite;

	

	bgTex.loadFromFile("Data/bg.png");
	bgSprite.setTexture(bgTex);
	bgSprite.setPosition(0,0);

	blockTexture.loadFromFile("Data/block1.png");
	blockSprite.setTexture(blockTexture);

	//Music initialisation
	Music lvlMusic;

	lvlMusic.openFromFile("Data/mus.ogg");
	lvlMusic.setVolume(50);
	lvlMusic.play();
	lvlMusic.setLoop(true);

	//player data
	float player_x = 60;
	float player_y = 60;

	const float gravity = 1;

	Texture PlayerTexture;
	PlayerTexture.loadFromFile("./Data/mainCharacter.png");

	Sprite PlayerSprite1;
	Sprite PlayerSprite2; 
	Sprite PlayerSprite3;
    Sprite PlayerSprite4;
	Sprite PlayerSprite5;
	Sprite PlayerSprite6;
	Sprite PlayerSprite7;
	

	
	bool onGround = false;

	float offset_y = 0;
	float velocityY = 0;

	float terminal_Velocity = 20;

	int PlayerHeight = 104;
	int PlayerWidth = 66;

	PlayerSprite1.setTexture(PlayerTexture);
	 PlayerSprite1.setTextureRect(IntRect(16, 10, 15, 33));
	 PlayerSprite1.setOrigin(8,33);

    
	PlayerSprite2.setTexture(PlayerTexture);
    PlayerSprite2.setTextureRect(IntRect(50,13, 23, 30));
	PlayerSprite2.setOrigin(12, 30);
	
	PlayerSprite3.setTexture(PlayerTexture);
    PlayerSprite3.setTextureRect(IntRect(89,12, 13, 31));
	 PlayerSprite3.setOrigin(7, 31);

	 PlayerSprite4.setTexture(PlayerTexture);
    PlayerSprite4.setTextureRect(IntRect(114,13, 23, 30));
	 PlayerSprite4.setOrigin(12, 30);

	 PlayerSprite5.setTexture(PlayerTexture);
    PlayerSprite5.setTextureRect(IntRect(89,12, 13, 31));
	 PlayerSprite5.setOrigin(7, 31);

	 PlayerSprite6.setTexture(PlayerTexture);
    PlayerSprite6.setTextureRect(IntRect(179,9, 17, 34));
	 PlayerSprite6.setOrigin(9, 34);

	 PlayerSprite7.setTexture(PlayerTexture);
    PlayerSprite7.setTextureRect(IntRect(209,21, 18, 22));
	 PlayerSprite7.setOrigin(9, 22);	

	// PlayerSprite3.setScale(3,3);
    // PlayerSprite3.setPosition(100, 700);
	
	//Checking variables 
	// float x = 400, y = 450;   // position of the feet
    float speedY = 0;
    int facing = 1;           // 1 = right, -1 = left
    int current = 1;          // which sprite to draw
    int step = 0;             // used for running
    bool jumping = false;
    bool sitting = false;


	//creating level array
	lvl = new char* [height];
	for (int i = 0; i < height; i += 1)
	{
		lvl[i] = new char[width];
	}

	for (int j = 0; j < width; j += 1)
	{
		lvl[13][j] = '#';
	}

	int jump = 0;

	Event event;

	//main loop
	while (window.isOpen())
	{

		 while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed)
            {
				if(event.key.code == Keyboard::Escape){
					window.close();
				}

                if (event.key.code == Keyboard::Right ||
                    event.key.code == Keyboard::Left)
                {
                    if (event.key.code == Keyboard::Right)
                        facing = 1;
                    else
                        facing = -1;          // flip

                    if (!sitting)
                    {
                        player_x += 10 * facing;
                        step++;
                        if (!jumping)
                            current = 2 + (step / 3) % 4;   // 2,3,4,5
                    }
                }

                if (event.key.code == Keyboard::Up && !jumping && !sitting)
                {
                    jumping = true;
                    speedY = -15;
                    current = 6;
                }

                if (event.key.code == Keyboard::Down && !jumping)
                {
                    sitting = true;
                    current = 7;
                }
            }

            if (event.type == Event::KeyReleased)
            {
                if (event.key.code == Keyboard::Down)
                    sitting = false;

                if (!jumping && !sitting)
                    current = 1;              // stand again
            }
        }
        // jump up and fall down
        if (jumping)
        {
            if(facing == 1){
               player_y += speedY;
               player_x+=2;
            }
             if(facing == -1){
               player_y += speedY;
               player_x-=2;
            }
           
            speedY += 1;          // gravity
            if (player_y >= 820)
            {
                onGround = true;
                jumping = false;
                current = 1;
            }
        }


		window.clear();
		
		display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, height, width, cell_size);
		 player_gravity(lvl,offset_y,velocityY,onGround,gravity,terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth);
		
		 Vector2f position(player_x, player_y);
		
	    PlayerSprite1.setPosition(player_x, player_y);
		Vector2f scale(3.f * facing, 3.f);
		
		PlayerSprite1.setPosition(position);  PlayerSprite1.setScale(scale);
        PlayerSprite2.setPosition(position);  PlayerSprite2.setScale(scale);
        PlayerSprite3.setPosition(position);  PlayerSprite3.setScale(scale);
        PlayerSprite4.setPosition(position);  PlayerSprite4.setScale(scale);
        PlayerSprite5.setPosition(position);  PlayerSprite5.setScale(scale);
        PlayerSprite6.setPosition(position);   PlayerSprite6.setScale(scale);
        PlayerSprite7.setPosition(position);  PlayerSprite7.setScale(scale);

		if (current == 1) window.draw(PlayerSprite1);
        if (current == 2) window.draw(PlayerSprite2);
        if (current == 3) window.draw(PlayerSprite3);
        if (current == 4) window.draw(PlayerSprite4);
        if (current == 5) window.draw(PlayerSprite5);
        if (current == 6) window.draw(PlayerSprite6);
        if (current == 7) window.draw(PlayerSprite7);

		window.display();

	}
	//stopping music and deleting level array
	lvlMusic.stop();
	for (int i = 0; i < height; i++)
	{
		delete[] lvl[i];
	}
	delete[] lvl;

	return 0;
}