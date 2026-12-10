#include "pico/i2c_microphone.h"
#include "usb_microphone.h"

// configuration
const struct i2c_microphone_config config = {
  .i2c = i2c1,
  .i2c_addr = 0x48,
  .i2c_sda = 6, // For the XAIO RP2040 SDA/SCL header: GPIO 6/7, I2C1 see: https://wiki.seeedstudio.com/XIAO-RP2040/
  .i2c_scl = 7, // For the Challenger RP2040 SDA/SCL header: GPIO 2/3, I2C1
  .sample_rate = 860,
  .sample_buffer_size = 1,
};

static volatile uint16_t latest_adc_sample;
static uint16_t usb_sample_buffer[SAMPLE_BUFFER_SIZE];
static int16_t adc_sample_history[4];
static int32_t adc_sample_sum;
static size_t adc_sample_history_index;
static size_t adc_sample_count;

// callback functions
void on_i2c_samples_ready();
void on_usb_microphone_tx_ready();

int main(void)
{
  // Initialize the ADS1115 and use its maximum continuous conversion rate.
  i2c_microphone_init(&config);
  int ads_configured = i2c_microphone_configure_ads1115() == 0;
  i2c_microphone_set_samples_ready_handler(on_i2c_samples_ready);

  // initialize the USB microphone interface
  usb_microphone_init();
  usb_microphone_set_tx_ready_handler(on_usb_microphone_tx_ready);
  if (ads_configured) {
    i2c_microphone_start();
  }

  while (1) {
    usb_microphone_task();
  }

  return 0;
}

void on_i2c_samples_ready()
{
  uint16_t raw_sample;
  i2c_microphone_read(&raw_sample, 1);

  int16_t sample = (int16_t)raw_sample;
  adc_sample_sum -= adc_sample_history[adc_sample_history_index];
  adc_sample_history[adc_sample_history_index] = sample;
  adc_sample_sum += sample;
  adc_sample_history_index = (adc_sample_history_index + 1) % 4;

  if (adc_sample_count < 4) {
    adc_sample_count++;
  }

  int16_t averaged_sample = (int16_t)(adc_sample_sum / (int32_t)adc_sample_count);
  latest_adc_sample = (uint16_t)averaged_sample;
}

void on_usb_microphone_tx_ready()
{
  // Hold each 860 SPS ADC reading across the 8 kHz USB audio frames.
  uint16_t sample = latest_adc_sample;
  for (size_t i = 0; i < SAMPLE_BUFFER_SIZE; i++) {
    usb_sample_buffer[i] = sample;
  }
  usb_microphone_write(usb_sample_buffer, sizeof(usb_sample_buffer));
}
