#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_milionar.h"

class milionar : public QMainWindow
{
    Q_OBJECT

public:
    milionar(QWidget *parent = nullptr);
    ~milionar();
  


private:
    Ui::milionarClass ui;

    void askQuestion();
    void applyJoker();
    void addScore();
    void endGame();
    void init();

public slots:
      void on_bNewGame_clicked();
      void on_bJoker1_clicked();
      void on_bJoker2_clicked();
      void on_bJoker3_clicked();
      void on_bAccept_clicked();
      void on_bSkip_clicked();
      void on_bEndGame_clicked();
      void on_mQuestions_triggered();
};

