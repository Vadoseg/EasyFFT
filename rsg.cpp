#include "rsg.h"
#include "constants.h"

RSG::RSG(QLineSeries* ts, QLineSeries* fs, QObject* parent)
  : QObject(parent), time_series(ts), freq_series(fs)
{
  freq_slider1 = new QSlider(Qt::Horizontal);
  freq_slider1->setRange(10, 200);
  freq_slider1->setValue(50); // Sin 50Hz

  freq_slider2 = new QSlider(Qt::Horizontal);
  freq_slider2->setRange(10, 200);
  freq_slider2->setValue(120); // Sin 120Hz

  noise_checkbox = new QCheckBox("Add white noise");

  connect(freq_slider1, &QSlider::valueChanged, this, &RSG::updateSignal);
  connect(freq_slider2, &QSlider::valueChanged, this, &RSG::updateSignal);
  connect(noise_checkbox, &QCheckBox::toggled, this, &RSG::updateSignal);
}

void RSG::updateSignal(){
  double freq1 = freq_slider1->value();
  double freq2 = freq_slider2->value();

  ComplexVector_t signal(window_size);
  QList<QPointF> time_points;
  for(int i = 0; i < window_size; ++i){
    double t = i / Fs;
    // NOTE: Sum of amplitudes of 2 sins
    double val = 1.0 * std::sin(2 * M_PI * freq1 * t) + 0.5 * std::sin(2 * M_PI * freq2 * t);

    if(noise_checkbox->isChecked())
      val += distr(gen);

    signal[i] = ComplexD_t(val, 0.0);
    time_points.append(QPointF(t, val));
  }
  time_series->replace(time_points);

  calcFFT(signal);

  QList<QPointF> freq_points;
  for(int k = 0; k < window_size/2; ++k){
    double freq = k * Fs/window_size;
    double magnitude = std::abs(signal[k])/window_size * 2; // Normalize
    freq_points.append(QPointF(freq, magnitude));
  }
  freq_series->replace(freq_points);

  time_series->chart()->axes(Qt::Horizontal).back()->setRange(0, window_size/Fs);
  time_series->chart()->axes(Qt::Vertical).back()->setRange(-2.5, 2.5);
  freq_series->chart()->axes(Qt::Horizontal).back()->setRange(0, Fs/2); // Nyquist freq (All that more then Fs/2 is mirrored Fs/2)
  freq_series->chart()->axes(Qt::Vertical).back()->setRange(0, 1.2);
}
