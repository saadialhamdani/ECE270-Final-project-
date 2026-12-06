#include "ofApp.h"

void ofApp::movePlayer() {
	if (gameOver || gameWon)
		return;

	oldPlayerRow = playerRow;
	oldPlayerCol = playerCol;

	// Try the requested direction first.
	int newRow = playerRow + dr[nextDir];
	int newCol = playerCol + dc[nextDir];

	if (openTile(newRow, newCol)) {
		playerRow = newRow;
		playerCol = newCol;
		dir = nextDir;
	} else {
		// If the turn is blocked, keep moving in the current direction.
		newRow = playerRow + dr[dir];
		newCol = playerCol + dc[dir];

		if (openTile(newRow, newCol)) {
			playerRow = newRow;
			playerCol = newCol;
		}
	}

	// Collect a regular pellet.
	if (maze[playerRow][playerCol] == 2) {
		maze[playerRow][playerCol] = 0;
		regularPellets++;
		pelletsRemaining--;
		score += 10;

		// Award one freeze charge every 50 regular pellets.
		if (next < 4 && regularPellets == sequence[next]) {
			freezeCharges++;
			next++;
		}
	}
	// Collect a power pellet.
	else if (maze[playerRow][playerCol] == 3) {
		maze[playerRow][playerCol] = 0;
		powerPellets++;
		pelletsRemaining--;
		score += 50;
		powerFrames = powerDuration;
	}

	if (pelletsRemaining == 0)
		gameWon = true;
}
