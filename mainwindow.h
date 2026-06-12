#pragma once
#include <QMainWindow>
#include <QChartView>
#include "rsg.h"

class MainWindow : public QMainWindow{
  Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  private:
    void createUI();

  private:
    QLineSeries* time_series = nullptr;
    QLineSeries* freq_series = nullptr;
    RSG* rsg = nullptr;
};
