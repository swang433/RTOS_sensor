#include "stm32c071.h"
#include <string.h>

#define GPIOA_EN        (1U << 0)
#define USART2_EN       (1U << 17)
#define RT_TX_BIT       ((1U << 2) | (1U << 3))
#define RX_TX_EN        RT_TX_BIT
#define UART_MODE       ((1U << 4) | (1U << 6))
#define UART_AF_MASK    ((1U << 8) | (1U << 12))

#if (RING_BUFFER_MODE)
ring_t rx_ring, tx_ring;

bool rb_put(ring_t *ring, uint8_t put_byte){
    uint8_t next_head = (ring->head + 1) % MAX_BUF_SIZE; 
    if (next_head == ring->tail) return false; 
    ring->buf[ring->head] = put_byte; 
    ring->head = next_head; 
    return true; 
}

bool rb_get(ring_t *ring, uint8_t *get_byte){
    if (ring->head == ring->tail) return false;
    *get_byte = ring->buf[ring->tail];
    ring->tail = (ring->tail + 1) % MAX_BUF_SIZE;
    return true;
}

// name must match the vector table entry in startup.s
void UART_IRQ(void){
    uint32_t isr = USART2_ISR;

    if (isr & USART_ISR_ORE)  USART2_ICR = USART_ICR_ORECF;
    if (isr & USART_ISR_RXNE) rb_put(&rx_ring, (uint8_t)USART2_RDR);   // reading RDR clears RXNE
    if ((isr & USART_ISR_TXE) && (USART2_CR1 & USART_CR1_TXEIE)){
        uint8_t b;
        if (rb_get(&tx_ring, &b)) USART2_TDR = b;        // writing TDR clears TXE
        else USART2_CR1 &= ~USART_CR1_TXEIE;             // nothing left to send
    }
}
#endif

void nvic_set_priority(uint32_t irqn, uint32_t priority){
    uint32_t reg_num = irqn >> 2; 
    uint32_t byte_pos = irqn & (3U); 
    uint32_t shift     = (byte_pos << 3) + 6; 

    uint32_t val = NVIC_IPR(reg_num);     
    val &= ~(0xFFUL << (byte_pos * 8));           // Clear the 8-bit field
    val |= ((priority & 0x03UL) << shift);        // Set the 2 priority bits
    NVIC_IPR(reg_num) = val;
}

void uart_init(void){
    RCC_IOPENR  |= RCC_IOPENR_GPIOAEN;
    RCC_APBENR1 |= RCC_APBENR1_USART2EN;

    GPIOA_MODER &= ~(0xFU << 4);                 // PA2, PA3 fields
    GPIOA_MODER |=  (0xAU << 4);                 // 10 10 = AF
    GPIOA_AFRL  &= ~(0xFFU << 8);
    GPIOA_AFRL  |=  (0x11U << 8);                // AF1, AF1
    USART2_BRR = USART2_BRR_115200;
#if(RING_BUFFER_MODE)
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
    nvic_set_priority(USART2_IRQn, 3);
    NVIC_ISER = 1U << USART2_IRQn;
#else
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE;
#endif
    USART2_CR1 |= USART_CR1_UE;
}

// naive polling functions 
BYTE poll_read(void){
    while (!(USART2_ISR & USART_ISR_RXNE)){
        if (USART2_ISR & USART_ISR_ORE){
            USART2_ICR = USART_ICR_ORECF;
        }
    }
    return (BYTE)(USART2_RDR & 0xFF); 
}

void poll_write(BYTE write_byte){
    while (!(USART2_ISR & USART_ISR_TXE)){}
    USART2_TDR = (BYTE)write_byte;
}

void poll_write_chunk(const char* s){
    const BYTE *bytes = (const BYTE *)s;
    size_t len = strlen(s);
    for (size_t i = 0; i < len; i++){
        poll_write(bytes[i]);
    }
}