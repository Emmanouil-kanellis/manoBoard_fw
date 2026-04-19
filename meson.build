project('f446re-blink', 'c',
  default_options: [
    'c_std=c11',
    'warning_level=2',
  ],
)

opencm3 = dependency(
  'opencm3_stm32f4',
  fallback: ['libopencm3', 'libopencm3_stm32f4'],
  default_options: ['target=stm32f4'],
)

ldscript = meson.project_source_root() / 'nucleo_f446re.ld'

elf = executable(
  'firmaware.elf',
  files('main.c', 'timer.c', 'debounce.c', 'matrix.c', 'uart.c', 'log_key.c'),
  dependencies: [opencm3],
  link_args: [
    '-T' + ldscript,
    '--specs=nosys.specs',
    '-nostartfiles',
    '-Wl,--gc-sections',
  ],
)

objcopy = find_program('arm-none-eabi-objcopy')
bin = custom_target('firmware.bin',
  input: elf,
  output: 'firmware.bin',
  command: [objcopy, '-O', 'binary', '@INPUT@', '@OUTPUT@'],
  build_by_default: true,
)

objdump = find_program('arm-none-eabi-objdump')

custom_target(
  'disassembly',
  input: elf,
  output: 'firmware.asm',
  command: [objdump, '-d', '-S', '@INPUT@'],
  capture: true,
  build_by_default: true
)

jlink = find_program('JLinkExe', required: true)

target_mcu = 'STM32F446RE'

# Configure flash.jlink from flash.in
flash_script = configure_file(
  input: 'flash.in',
  output: 'flash.jlink',
  configuration: {
    # Use @BINARY@ in flash.in
    'BINARY': bin.full_path(),
  },
)

run_target(
  'flash',
  command: [
    jlink,
    '-device', target_mcu,
    '-speed', '4000',
    '-if', 'SWD',
    '-CommanderScript', flash_script,
  ],
  depends: [elf, bin],
)
