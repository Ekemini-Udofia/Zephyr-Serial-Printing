#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define LED_BUILTIN DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_BUILTIN, gpios);

int main(void) {
  uint32_t loop_count = 0;

  if (!gpio_is_ready_dt(&led)) {
    return 0;
  }

  gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);

  printk("\n----Zephy Boot Sequence COmplete----\n");
  printk("----Target Hardware: F401 Blackpill----\n");

  while (true) {
    gpio_pin_toggle_dt(&led);

    loop_count++;
    
    printk("\nLED Toggled. Total LED blinks: %u\n", loop_count);

    k_msleep(1000);
  }
  return 0;
}