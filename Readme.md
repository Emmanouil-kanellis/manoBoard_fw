meson setup build --cross-file cross/arm-none-eabi.ini -Dlibopencm3:target=stm32f4
meson compile -C build
meson compile -C build flash

arm-none-eabi-gdb -x debug.gdb

minicom -D /dev/ttyACM0 -b 115200

git clone https://github.com/libopencm3/libopencm3.git subprojects/libopencm3