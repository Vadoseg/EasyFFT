#pragma once
#include <QLineSeries>
#include <QCheckBox>
#include <QObject>
#include <QSlider>
#include <QChart>
#include <random>

/**
 * @brief RSG - Random Signal Generator
 */
class RSG : public QObject{
  Q_OBJECT

  public:
    QCheckBox* noise_checkbox = nullptr;
    QSlider* freq_slider1 = nullptr;
    QSlider* freq_slider2 = nullptr;

  public:
    RSG(QLineSeries* ts, QLineSeries* fs, QObject* parent = nullptr);

  public slots:
    void updateSignal();

  private:
    std::normal_distribution<double> distr{0.0, 0.4};
    std::default_random_engine gen;
    QLineSeries* time_series = nullptr;
    QLineSeries* freq_series = nullptr;
};
