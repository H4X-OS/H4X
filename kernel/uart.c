


#include "types.h"
#include "memlayout.h"
#include "riscv.h"

#define UART_RHR 0
#define UART_THR 0
#define UART_LSR 5
#define LSR_RX_READY 0x01
#define LSR_TX_IDLE  0x20

static volatile uint8 *const uart = (volatile uint8 *)UART0;

void uartinit(void) {

}

void uartputc(int c) {
  while ((uart[UART_LSR] & LSR_TX_IDLE) == 0) {}
  uart[UART_THR] = (uint8)c;
}

int uartgetc(void) {
  if ((uart[UART_LSR] & LSR_RX_READY) == 0) return -1;
  return uart[UART_RHR];
}
