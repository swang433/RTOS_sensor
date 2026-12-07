#include "FreeRTOS.h"
#include "task.h"
#include "stm32c071.h"

int main(void){
    uart_init(); 
    poll_write_chunk("boot\r\n"); 
    while(1)poll_write(poll_read());
}