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

  LDR R0, =0x00001111
  LDR R1, =0x00002222
  LDR R2, =0x00003333
  
  PUSH{R0}
  PUSH{R1}
  PUSH{R2}
  
  POP{R3-R5}
  
  LDR R0, =5
  MOV R3, R0	;will be the counter for the subroutine
  BL factorial ;branch link to the factorial subroutine
  
  LDR R0, = string1 ;loading the address of string 1 into r0
  BL vowelCount
  MOV R5, R3	;vowel count of string 1
  
  LDR R0, = string2 
  BL vowelCount
  MOV R6, R3

  ENDP         


  ALIGN
factorial PROC
loop
	SUBS R3, R3, #1
	CMP R3, #0
	BEQ finish	;branch equal --> if value at register R0 = 0
	MUL R0, R0, R3
	B loop
finish
	BX LR
	
	ENDP
		
		
string1
	  DCB		"ENSE 352 is fun and I am learning ARM assembly!",0

string2
	  DCB		"Yes I really love it!",0


  ALIGN
vowelCount  PROC
  MOV R3, #0	;vovel counter
loop2
  ;PUSH {R1}	;save R1 to the stack pointer
  LDRB	R1,[R0], #1	;load byte from R0 and into R1 and increment R0
  CMP R1, #0	; check for null terminator
  BEQ endLoop
  
  
   ; Check if character is a vowel using ASCII values
  CMP R1, #65         ; ASCII for 'A'
  BEQ incrementCounter
  CMP R1, #69         ; ASCII for 'E'
  BEQ incrementCounter
  CMP R1, #73         ; ASCII for 'I'
  BEQ incrementCounter
  CMP R1, #79         ; ASCII for 'O'
  BEQ incrementCounter
  CMP R1, #85         ; ASCII for 'U'
  BEQ incrementCounter
  CMP R1, #97         ; ASCII for 'a'
  BEQ incrementCounter
  CMP R1, #101        ; ASCII for 'e'
  BEQ incrementCounter
  CMP R1, #105        ; ASCII for 'i'
  BEQ incrementCounter
  CMP R1, #111        ; ASCII for 'o'
  BEQ incrementCounter
  CMP R1, #117        ; ASCII for 'u'
  BEQ incrementCounter
  
  
  B loop2

incrementCounter
	ADD R3, R3, #1	;increment counter
	B loop2

endLoop		
  ;POP {R1} ;restore R1
  BX LR

  ENDP

  END
