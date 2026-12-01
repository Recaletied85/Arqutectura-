#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdint.h>

/* version mediante polling
void UART_init(void) {
    uint16_t ubrr = 103; 
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr);
        UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    
    // 8 bits de datos, sin paridad, 1 bit de parada
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_transmit(uint8_t data) {
    //  buffer vacío
    while (!(UCSR0A & (1 << UDRE0))) {
    }
    UDR0 = data;
}

uint8_t UART_receive(void) {
    // Esperar a que llegue un dato
    while (!(UCSR0A & (1 << RXC0))) {
    }
    return UDR0;
}

int main(void) {
    UART_init();
    uint8_t dato;

    while (1) {
        dato = UART_receive(); // Espera el carácter
        UART_transmit(dato);   // Devuelve el mismo carácter (eco)
    }
}*/


Version mediante interrupcion de recepcion

void UART_init(void) {
    uint16_t ubrr = 103; // 9600 baudios @ 16 MHz
    UCSR0A = 0;
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr);
    
    // Habilitar RX, TX y la interrupción de recepción completa (RXCIE0)
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
    
    // Formato 8N1
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_transmit(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0))) {
    }
    UDR0 = data;
}

// Rutina de servicio de interrupción (se dispara al recibir un byte)
ISR(USART_RX_vect) {
    uint8_t dato = UDR0; // Leer el dato recibido limpia la bandera automáticamente
    UART_transmit(dato); // Enviar el eco
}

int main(void) {
    UART_init();
    sei(); // Habilitar interrupciones globales

    while (1) {
        // El micro queda libre para otras tareas; el eco ocurre en la ISR
    }
}