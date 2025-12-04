; Put your name and a title for the program here

;;; Directives
  PRESERVE8
  THUMB  
			
			
;;; Equates

INITIAL_MSP	EQU		0x20001000	; Initial Main Stack Pointer Value	Allocating 
								              ; 1000 bytes to the stack as it grows down.
			     
								    
; Vector Table Mapped to Address 0 at Reset
; Linker requires __Vectors to be exported

  AREA    RESET, DATA, READONLY
  EXPORT  __Vectors

__Vectors	DCD		INITIAL_MSP			; stack pointer value when stack is empty
        	DCD		Reset_Handler		; reset vector
	 		
  ALIGN

;The program
; Linker requires Reset_Handler

  AREA    MYCODE, CODE, READONLY



  ENTRY
  EXPORT	Reset_Handler

  ALIGN
			
Reset_Handler	PROC                                

  BL main
  LDR R0, =0x12345678	;input 1
  MOV R1, #0x1	;rotation amount input 000001
  BL rotateLeftRight1
  LDR R0, =0x12345678	;input 1
  MOV R1, #0x21	;rotation amount input 100001
  BL rotateLeftRight1
  LDR R0, =0x12345678	;input 1
  MOV R1, #0	;rotation amount input 000000
  BL rotateLeftRight1
  

  ENDP         

  ALIGN
main PROC
	PUSH{LR}
	MOV R0, #0x00000F00
	BL checkEleventh
	BL setThreeClearSeven
	BL numberCount
	POP{LR}
	BX LR

checkEleventh
	MOV R2, R0, LSR #10	;shift 11th bith of R0 to the first position and save it in R2
	AND R1, R2, #0x00000001
	BX LR
setThreeClearSeven
	MOV R0, #0x00000FF0
	ORR R0, R0, #0x08	;set bit 3 to 1
	AND R0, R0, #0x7F	;0111 1111
	BX LR
numberCount
	MOV R3, #31	;counter
	MOV R4, R0
loop
	MOV R2, #0	;reset r2 everytime
	MOV R4, R4, LSR #1	;shift r4 positions to the right a total of 31 times basically
	AND R2, R4, #0x00000001	;place the masked r4 value into R2 so that it will only ever be a 1 or a zero
	ADD	R5, R5, R2	;r5 counts the zeros
	SUBS R3, R3, #1	;decrement
	BNE loop	; will loop as long as R3 is not 0
	
	MOV R1, R5
	BX LR
	
	ENDP
rotateLeftRight1 PROC
	MOV R2, R0
	AND R3, R1, #0xF	;extract bits 3 to 0
	CMP R3, #0	;test if rotation amount is 0
	BEQ exit
		
	LDR R5, =0xFFFF
	AND R2, R2, R5	;mask lower 16
	
	AND R6, R1, #(1 <<5)	; get the fifth bit of the rotation input to determine rotation direction and store it in R6
	CMP R6, #0	;compare the 5th bit to 0 to see what direction to rotate
	BEQ right

left
	MOV R10, #16
	SUB R3, R10, R3  	;rotates right by complemented for a siulated left rotation
	ROR R2, R2, R3
	ROR R2, R2, #16	;realign to the end
	BIC R0, R0, R5	;clear lower 16 bits so that the rotated new one in R4 can be inserted
	ORR R0, R0, R2	
	B exit

right
	ROR R2, R2, R3
	BIC R0, R0, R5	;clear lower 16 bits
	ORR R0, R0, R2
exit
	BX LR
	
	
	
	
	
	BX LR

	ENDP
	END