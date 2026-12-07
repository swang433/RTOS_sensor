set -euo pipefail

cd "$(dirname "$0")"

if [ $# -lt 1 ]; then
    set --
    for f in *.c; do
        set -- "$@" "$f"
    done
fi

RTOS=FreeRTOS
PORT=$RTOS/portable/GCC/ARM_CM0

RTOS=FreeRTOS
PORT=$RTOS/portable/GCC/ARM_CM0

arm-none-eabi-gcc -mcpu=cortex-m0plus -mthumb -nostdlib -Wall \
    -I. -I$RTOS/include -I$PORT \
    -T linker.ld -o firmware.elf startup.s "$@" \
    $RTOS/tasks.c $RTOS/list.c $PORT/port.c $PORT/portasm.c \
    $RTOS/portable/MemMang/heap_4.c -lgcc
arm-none-eabi-objcopy -O binary firmware.elf firmware.bin
arm-none-eabi-size firmware.elf

echo "built firmware.elf and firmware.bin"