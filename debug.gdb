set confirm off
set pagination off
file build/firmaware.elf


target remote localhost:2331
monitor reset
b debounce.c:36
b debounce.c:39
b debounce.c:47
b debounce.c:59

define run_to_main
    thbreak main
    continue
end