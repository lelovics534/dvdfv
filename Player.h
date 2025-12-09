#pragma once
#include <iostream>
#include <qmetatype.h>
class Player
{
private:
	QString name;
	float score;
	int difficulty;
	bool random;
public:
	Player(QString name, int difficulty, bool random) : name(name), score(0), difficulty(difficulty), random(random) {}
	QString getName() { return name; };
	int getDifficulty() { return difficulty; };
	float getScore() { return score; };
	void setScore(float s) { score = s; };
	bool getRandom() { return random ; };
};

