#include "milionar.h"
#include <iostream>
#include "Loader.h"
#include "Player.h"
Player* player;

std::list <Question> questions;
Question* currentQuestion;

milionar::milionar(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    init();

}

milionar::~milionar(){
}

void milionar::askQuestion()
{
    if (questions.empty()) {
        endGame();
        return;
    }
    ui.rbOpt1->setDisabled(false);
    ui.rbOpt2->setDisabled(false);
    ui.rbOpt3->setDisabled(false);
    ui.rbOpt4->setDisabled(false);

    int index = 0;
    if (player->getRandom()) {
        index = rand() % questions.size();
    }
    currentQuestion = new Question(*std::next(questions.begin(), index));
    questions.erase(std::next(questions.begin(), index));
    
   
    ui.eQuestion->setText(QString::fromStdString(currentQuestion->getText()));
    ui.rbOpt1->setText(QString::fromStdString(currentQuestion->getAnswers().at(0)));
    ui.rbOpt2->setText(QString::fromStdString(currentQuestion->getAnswers().at(1)));
    ui.rbOpt3->setText(QString::fromStdString(currentQuestion->getAnswers().at(2)));
    ui.rbOpt4->setText(QString::fromStdString(currentQuestion->getAnswers().at(3)));

}


void milionar::on_bNewGame_clicked() {
    QString name = ui.ePlayerName->text();
    int difficulty = ui.cbDifficulty->currentIndex();
    bool random = ui.chbRandom->isChecked();
    player = new Player(name, difficulty, random);
    ui.ePlayerScore->setText(QString::number(player->getScore()));
    if (difficulty == 0) {
        ui.bJoker1->setDisabled(false);
        ui.bJoker2->setDisabled(false);
        ui.bJoker3->setDisabled(false);
    }
    if (difficulty == 1) {
        ui.bJoker1->setDisabled(false);
        ui.bJoker2->setDisabled(false);
    }
    if (difficulty == 2) {
        ui.bJoker1->setDisabled(false);
    }
 
    ui.bEndGame->setDisabled(false);
    ui.rbOpt1->setDisabled(false);
    ui.rbOpt2->setDisabled(false);
    ui.rbOpt3->setDisabled(false);
    ui.rbOpt4->setDisabled(false);
    ui.bSkip->setDisabled(false);
    ui.bAccept->setDisabled(false);

    ui.ePlayerName->setDisabled(true);
    ui.cbDifficulty->setDisabled(true);
    ui.chbRandom->setDisabled(true);

    askQuestion();
}
void milionar::applyJoker() {
    switch (currentQuestion->getCorrectIndex()) {
    case 0:
        ui.rbOpt2->setDisabled(true);
        ui.rbOpt3->setDisabled(true);
        break;
    case 1:
        ui.rbOpt4->setDisabled(true);
        ui.rbOpt3->setDisabled(true);
        break;
    case 2:
        ui.rbOpt1->setDisabled(true);
        ui.rbOpt4->setDisabled(true);
        break;
    case 3:
        ui.rbOpt1->setDisabled(true);
        ui.rbOpt2->setDisabled(true);
        break;
    }
}

void milionar::on_bJoker1_clicked() {
    applyJoker();
    ui.bJoker1->setDisabled(true);
}

void milionar::on_bJoker2_clicked() {
    applyJoker();
    ui.bJoker2->setDisabled(true);
}

void milionar::on_bJoker3_clicked() {
    applyJoker();
    ui.bJoker3->setDisabled(true);
}

void milionar::on_bAccept_clicked() 
{
    switch (currentQuestion->getCorrectIndex()) {
    case 0:
        if (ui.rbOpt1->isChecked()) 
        {
            addScore();
            return;
        }
    case 1:
        if (ui.rbOpt2->isChecked())
        {
            addScore();
            return;
        }
    case 2:
        if (ui.rbOpt3->isChecked())
        {
            addScore();
            return;
        }
    case 3:
        if (ui.rbOpt4->isChecked())
        {
            addScore();
            return;
        }
    }
    player->setScore(player->getScore() - 1);
    askQuestion();
}


void milionar::on_bSkip_clicked() {
    player->setScore(player->getScore() - 0.5);
    askQuestion();
}

void milionar::on_bEndGame_clicked()
{
    endGame();
}

void milionar::on_mQuestions_triggered()
{
    //TODO add code to load questions via file dialog here. Also, enable all other actions after loading the questions.
}

void milionar::endGame() {
    ui.ePlayerScore->setText(QString::number(player->getScore()));
    init();
}

void milionar::addScore()
{
    player->setScore(player->getScore() + 1);
    askQuestion();
}


void milionar::init() {

    questions = loadQuestionsFromCsv("questions.csv");
    ui.bJoker1->setDisabled(true);
    ui.bJoker2->setDisabled(true);
    ui.bJoker3->setDisabled(true);
    ui.bEndGame->setDisabled(true);
    ui.rbOpt1->setDisabled(true);
    ui.rbOpt2->setDisabled(true);
    ui.rbOpt3->setDisabled(true);
    ui.rbOpt4->setDisabled(true);
    ui.bSkip->setDisabled(true);
    ui.bAccept->setDisabled(true);

    ui.cbDifficulty->setDisabled(false);
    ui.chbRandom->setDisabled(false);
}