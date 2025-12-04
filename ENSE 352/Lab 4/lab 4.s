;;; RCC is att 0x4002'1000 length=1024b(256 Words)
;;; GPIOA is at 0x4000'800
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;; Project: Lab $ - Nested subroutine examples 
;;; File: main.c
;;; Class: ense352
;;; Date: 
;;; Programmer: T. Douglas
;;; Description:

;;; Directives
	thumb

;;; Vector definitions

	area vector_table, data, readonly
__Vectors
	DCD	0x20002000		; initial stack pointer value
	DCD	Reset_Handler	; program entry point
	export __Vectors

	align

;;; Our mainline code begins here
	area	mainline, code
	entry
	export	Reset_Handler

;;; Procedure definitions
;;; Equates
RCC_BASE	EQU 0x40021000
GPIOA_BASE	EQU 0x40010800
INITIAL_MSP	EQU	0x20001000	    ; Initial Main Stack Pointer Value
RCC_APB2ENR	EQU	0x40021018	    ; APB2 Peripheral Clock Enable Register
GPIOA_CRL	EQU 0x40010800		; Port configuration for Register PA0 -> PA7
GPIOC_CRH	EQU	0x40011004    ;  Port Configuration Register for PC15 -> PC8
GPIOA_ODR   EQU 0x4001080C       ; GPIOA Output Data Register (ODR)
GPIOC_IDR 	EQU 0x40011008


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;; Description:
;;;
Reset_Handler proc
	bl clock_config
	bl gpioa_config
	bl gpioa_odr_config
	bl phase2
	bl gpioc_config
	bl gpioc_idr_read

loop
    B loop

    BX LR
	endp
clock_config proc
	LDR	R6, = RCC_APB2ENR	; R6 will contain the address of the reset clock registers
	LDR R0, [R6]
	ORR R0, R0, #(1<<2)	;enabled GPIOA clock(bit 2)
	ORR R0, R0, #(1 << 4)	; enabled GOPIOC clock (bit 4)
	STR	R0, [R6]
	bx lr
	endp
	
	;;LED pin
gpioa_config proc
	LDR	R6, = GPIOA_CRL
	LDR R0, [R6]
	BIC R0, R0, #(0xF << 20) ; Clear bits [23:20] (for PA5)
	ORR R0, R0, #(0x3 << 20) ; Set bits [23:20] to '0001' (open drain, 50 MHz)
	STR R0, [R6]           ; Store the updated value back to GPIOA_CRL
	bx lr
	endp
gpioa_odr_config proc
	; Set PA5 to high (turn on LED)
    LDR R6, =GPIOA_ODR            ; Load GPIOA_ODR address into R6
    LDR R0, [R6]                  ; Load current value of GPIOA_ODR
    ORR R0, R0, #(1 << 5)         ; Set PA5 to high (set bit 5) ON
    STR R0, [R6]
	BX LR
	endp
phase2 proc
	PUSH{LR}
	LDR R6, =GPIOA_ODR            ; Load GPIOA_ODR address into R6
    LDR R0, [R6]                  ; Load current value of GPIOA_ODR
	MOV R3, #10	;counter
	B blink
	;;loop start
blink	
	SUBS R3, R3, #1
	EOR R0, R0, #(1 << 5)         ; Set PA5 to high 1 0r 0 alternatively
	;BL delay
    STR R0, [R6]
	
	BNE blink	;loop as long as Z flag is not 0 which is set by R3 being s
	;;; end of loop
	AND R0, R0, #(0 << 5)         ; Set PA5 to low OFF
    STR R0, [R6]
	POP{LR}
	BX LR
	endp
	;;Blue button config not needed since default mode is already 4 
gpioc_config proc
	LDR	R6, = GPIOC_CRH	    ; loads base address of gpio port c into R6
	LDR	R0,[R6]				; then we reconfigure the offset to access the pin 13 of c
	BIC R0, R0, #(0xF << 20) ; Clear bits [23:20] (for PC 13)
	ORR R0, R0, #(0x4 << 20) ; Set bits [23:20] to '0100' (input mode floating input)
	STR R0, [R6]           ; Store the updated value back to GPIOA_CRL
	BX LR
	endp
gpioc_idr_read proc
	PUSH {LR}
not_pressed
	LDR R6, =GPIOA_ODR            ; Load GPIOA_ODR address into R6
    LDR R0, [R6]                  ; Load current value of GPIOA_ODR
    AND R0, R0, #(0 << 5)         ; Set PA5 to LOW (set bit 5) OFF
    STR R0, [R6]
	
	
	LDR R6, = GPIOC_IDR            ; Load GPIOC_IDR address into R6
	LDR R0, [R6]                   ; Load current value of GPIOC_IDR
	MOV R2, #(1 << 13)             ; Set R2 to mask PC13
	TST R0, R2                     ; Test if PC13 is low (button pressed)
	BEQ pressed                    ; Branch to 'pressed' if PC13 is low (button press detected)
	B not_pressed                 ; Otherwise, continue checking
pressed
	BL gpioa_odr_config            ; Call function to turn on LED or toggle
	B not_pressed                 ; Return to checking button state

	POP {LR}
	BX LR
	endp

	

delay proc
    MOV R1, #0x00100000  ;fffff is good enough for a delay 
delay_loop
    SUBS R1, R1, #1     ; Decrement the delay counter (R1)
    BNE delay_loop      ; If R1 != 0, branch to delay_loop and continue
    BX LR               ; Return from the function when done
	endp
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;; End of assembly file
	align
	end