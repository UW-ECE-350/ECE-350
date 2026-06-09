.syntax unified //using unified syntax for ARM and Thumb instructions
.cpu cortex-m4 //tells Assembler to generate instructions for Cortex-M4 
.thumb //tells Assembler to use Thumb instruction set

.global SVC_Handler //indicates to the linker that this function exists
.thumb_func //marks the following symbol as a Thumb function *Required above every function, otherwise will Hardfault! 

SVC_Handler: //function name
//This function serves as a wrapper of SVC_Handler_Main, and passes in the correct stack pointer
	TST LR, 4 //Tests bit2 in LR (4 is 0b100, i.e. bit2 is 1)
	ITE EQ //If Then Else, Equal condition
	MRSEQ R0, MSP //If bit2 was 0, processor was using MSP as stack pointer --copy MSP to R0 in order to pass it into the C function
	MRSNE R0, PSP //Otherwise, processor was using PSP, pass in PSP
	B SVC_Handler_Main //Go to the C function, where we can write kernel code conveniently in C
