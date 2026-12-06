#include "ofApp.h"

void ofApp::setup() {
	ofSetFrameRate(60);
	ofSetFullscreen(true);
	ofBackground(0);
	restart();
}

void ofApp::update() {
	if (gameOver || gameWon) return;
	frameCount++;
	oldPlayerRow = playerRow;
	oldPlayerCol = playerCol;
	for (int i = 0; i < 4; i++) {
		ghosts[i].oldRow = ghosts[i].row;
		ghosts[i].oldCol = ghosts[i].col;
	}

	bool playerTurn = frameCount % playerInterval == 0;
	bool ghostTurn = frameCount % ghostInterval == 0;
	if (playerTurn) movePlayer();
	if (ghostTurn && !gameWon) moveGhosts(ghosts, 4);

	if ((playerTurn || ghostTurn) && !gameWon) {
		for (int i = 0; i < 4; i++) {
			if (!checkCollision(ghosts[i])) continue;
			if (powerFrames > 0) {
				score += 200;
				ghostsCaught++;
				int col = 8 + i;
				if (playerRow == 10 && playerCol == col) col = 12;
				ghosts[i] = { 10, col, 10, col, 0, i };
			} else {
				lives--;
				powerFrames = freezeFrames = 0;
				gameOver = lives == 0;
				if (!gameOver) {
					playerRow = oldPlayerRow = 15;
					playerCol = oldPlayerCol = 10;
					dir = nextDir = 3;
					for (int j = 0; j < 4; j++)
						ghosts[j] = { 10, 8 + j, 10, 8 + j, 0, j };
					frameCount = 0;
				}
				break;
			}
		}
	}
	powerFrames = myClamp(powerFrames - 1, 0, powerDuration);
	freezeFrames = myClamp(freezeFrames - 1, 0, freezeDuration);
}

void ofApp::draw() {
	screenWidth = ofGetWidth();
	screenHeight = ofGetHeight();
	int w = screenWidth - 40, h = screenHeight - 100;
	tileSize = (w < h ? w : h) / 21;
	if (tileSize < 1) tileSize = 1;
	x0 = (screenWidth - 21 * tileSize) / 2;
	y0 = (screenHeight - 21 * tileSize) / 2;
	drawMap();
	ofFill();

	// Player
	float px = myMap(playerCol, 0, 21, x0, x0 + 21 * tileSize);
	float py = myMap(playerRow, 0, 21, y0, y0 + 21 * tileSize);
	ofSetColor(255, 255, 0);
	ofDrawCircle(px + tileSize / 2.0f, py + tileSize / 2.0f, tileSize * 0.4f);

	// Red, pink, blue and orange
	int colors[4][3] = { { 255, 0, 0 }, { 255, 100, 180 }, { 0, 200, 255 }, { 255, 165, 0 } };
	for (int i = 0; i < 4; i++) {
		int t = ghosts[i].type;
		if (powerFrames > 0)
			ofSetColor(80, 80, 255);
		else
			ofSetColor(colors[t][0], colors[t][1], colors[t][2]);
		float gx = x0 + (ghosts[i].col + 0.12f) * tileSize;
		float gy = y0 + (ghosts[i].row + 0.12f) * tileSize;
		ofDrawRectangle(gx, gy, tileSize * 0.76f, tileSize * 0.76f);
	}

	// Scoreboard
	ofSetColor(255);
	ofDrawBitmapString("Score: " + ofToString(score), x0, y0 - 30);
	ofDrawBitmapString("Lives: " + ofToString(lives), x0 + 180, y0 - 30);
	ofDrawBitmapString("Freeze: " + ofToString(freezeCharges), x0 + 320, y0 - 30);
	ofDrawBitmapString("Pellets left: " + ofToString(pelletsRemaining), x0, y0 - 12);
	if (powerFrames > 0) ofDrawBitmapString("POWER MODE", x0 + 180, y0 - 12);
	if (freezeFrames > 0) ofDrawBitmapString("GHOSTS FROZEN", x0 + 320, y0 - 12);
	ofDrawBitmapString("WASD / Arrows: Move   SPACE: Freeze   R: Restart   F: Fullscreen", x0, y0 + 21 * tileSize + 22);

	if (gameWon || gameOver) {
		int cx = screenWidth / 2, cy = screenHeight / 2;
		ofSetColor(0);
		ofDrawRectangle(cx - 162, cy - 40, 325, 80);
		ofSetColor(255, 255, 0);
		ofDrawBitmapString(gameWon ? "YOU WIN!" : "GAME OVER", cx - 40, cy - 10);
		ofSetColor(255);
		ofDrawBitmapString("Press R to restart", cx - 76, cy + 15);
	}
}

void ofApp::keyPressed(int key) {
	if (key == 'f' || key == 'F') {
		ofToggleFullscreen();
		return;
	}
	if (key == 'r' || key == 'R') {
		restart();
		return;
	}
	if (gameOver || gameWon) return;
	if (key == 'w' || key == 'W' || key == OF_KEY_UP)
		nextDir = 0;
	else if (key == 'd' || key == 'D' || key == OF_KEY_RIGHT)
		nextDir = 1;
	else if (key == 's' || key == 'S' || key == OF_KEY_DOWN)
		nextDir = 2;
	else if (key == 'a' || key == 'A' || key == OF_KEY_LEFT)
		nextDir = 3;
	else if (key == ' ' && freezeCharges > 0 && freezeFrames == 0) {
		freezeCharges--;
		freezeFrames = freezeDuration;
	}
}

void ofApp::restart() {
	makeMap();
	fillSequence(sequence, 4);
	playerRow = oldPlayerRow = 15;
	playerCol = oldPlayerCol = 10;
	dir = nextDir = 3;
	for (int i = 0; i < 4; i++)
		ghosts[i] = { 10, 8 + i, 10, 8 + i, 0, i };
	lives = 3;
	score = regularPellets = powerPellets = ghostsCaught = 0;
	freezeCharges = next = frameCount = powerFrames = freezeFrames = 0;
	seed = 12345;
	gameWon = gameOver = false;
}
