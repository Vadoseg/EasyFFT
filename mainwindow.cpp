#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent){
  createUI();
  rsg->updateSignal();
}

MainWindow::~MainWindow(){

}


void MainWindow::createUI(){
  auto* central_widget = new QWidget(this);
  setCentralWidget(central_widget);

  time_series = new QLineSeries();
  auto* time_chart = new QChart();
  time_chart->addSeries(time_series);
  time_chart->createDefaultAxes();
  time_chart->setTitle("Time domain (Signal)");
  time_chart->legend()->hide();
  auto* time_view = new QChartView(time_chart);

  freq_series = new QLineSeries();
  auto* freq_chart = new QChart();
  freq_chart->addSeries(freq_series);
  freq_chart->createDefaultAxes();
  freq_chart->setTitle("Frequency domain (Spectre FFT)");
  freq_chart->legend()->hide();
  auto* freq_view = new QChartView(freq_chart);

  rsg = new RSG(time_series, freq_series, this);

  auto* control_layout = new QHBoxLayout();
  control_layout->addWidget(new QLabel("Frequency 1 (Hz): "));
  control_layout->addWidget(rsg->freq_slider1);
  control_layout->addWidget(new QLabel("Frequency 2 (Hz):"));
  control_layout->addWidget(rsg->freq_slider2);
  control_layout->addWidget(rsg->noise_checkbox);

  auto* main_layout = new QVBoxLayout(central_widget);
  main_layout->addWidget(time_view);
  main_layout->addWidget(freq_view);
  main_layout->addLayout(control_layout);

  resize(800,600);
}
