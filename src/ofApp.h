#pragma once
#include "ofMain.h"

struct Ghost {
	int row;
	int col;
	int oldRow;
	int oldCol;
	int direction;
	int type;
};

class ofApp : public ofBaseApp {
public:
	// openFrameworks functions
	void setup();
	void update();
	void draw();
	void keyPressed(int key);

	// Maze and distance matrices
	int maze[21][21];
	int redDistance[21][21];
	int pinkDistance[21][21];

	// Screen coordinates
	int tileSize = 25;
	int x0 = 20;
	int y0 = 60;

	// Direction arrays
	// Up, Right, Down, Left
	int dr[4] = { -1, 0, 1, 0 };
	int dc[4] = { 0, 1, 0, -1 };

	// Player position
	int playerRow = 15;
	int playerCol = 10;

	int oldPlayerRow = 15;
	int oldPlayerCol = 10;

	int dir = 3;
	int nextDir = 3;

	// Ghost array
	Ghost ghosts[4];

	// Score and lives
	int score = 0;
	int lives = 3;

	int regularPellets = 0;
	int powerPellets = 0;
	int ghostsCaught = 0;
	int pelletsRemaining = 232;

	// Game state
	bool gameWon = false;
	bool gameOver = false;

	// Movement timing
	int frameCount = 0;
	int playerInterval = 12;
	int ghostInterval = 20;

	// Power mode and freeze timing
	int powerFrames = 0;
	int freezeFrames = 0;

	int powerDuration = 360;
	int freezeDuration = 120;

	// Freeze charge sequence
	int freezeCharges = 0;
	int sequence[4];
	int next = 0;

	// Random number seed
	unsigned int seed = 12345;

	// Custom mathematical functions
	int myRandom(int limit);

	float myMap(float x, float a, float b,
		float c, float d);

	int myClamp(int x, int low, int high);

	// Maze functions
	void makeMap();
	void drawMap();
	bool openTile(int row, int col);

	// Breadth-first search functions
	void clearDistance(int d[][21]);

	void calculateDistance(int d[][21],
		int row, int col);

	int findDirection(int d[][21],
		int row, int col);

	// Sequence function
	void fillSequence(int a[], int n);

	// Player and ghost movement
	void movePlayer();
	void moveGhosts(Ghost g[], int n);

	// Collision detection
	bool checkCollision(Ghost g);

	// Game reset
	void restart();
	int screenWidth = 0;
	int screenHeight = 0;
};
