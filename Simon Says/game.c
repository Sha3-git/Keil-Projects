#include "stm32f10x.h"
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "delay.h"
#include "lights_sequence.h"


static uint16_t * GEN_RAND(){
	static uint16_t combination[10] = {};
	for(uint16_t i = 0; i < 10; i++){
		combination[i] = rand() % 4;
	}
	return combination;
}
static void SIMON_SAYS(uint16_t *answer, uint16_t rounds){
	for(uint16_t i = 0; i < rounds; i++){
        switch (answer[i]) {
			case 0:
				GPIOA->ODR |= (1 << 0);
				PATTERN_DELAY();
				GPIOA->ODR &= ~(1 << 0);
				SLOW_DELAY();
			break;
			case 1:
				GPIOA->ODR |= (1 << 1);
				PATTERN_DELAY();
				GPIOA->ODR &= ~(1 << 1);
				SLOW_DELAY();
			break;
			case 2:
				GPIOA->ODR |= (1 << 4);
				PATTERN_DELAY();
				GPIOA->ODR &= ~(1 << 4);
				SLOW_DELAY();
			break;
			case 3:
				GPIOB->ODR |= (1 << 0);
				PATTERN_DELAY();
				GPIOB->ODR &= ~(1 << 0);
				SLOW_DELAY();
			default:
				break;
		}
	}
}

static void SCORE(uint16_t score, uint16_t *score_to_bin) {
    for (int i = 3; i >= 0; i--) {
        score_to_bin[i] = score % 2;
        score /= 2;
    }
}


void GAME() {
    uint16_t *answer = GEN_RAND();
    PATTERN_DELAY();
    bool failed = false;
    uint16_t rounds = 0;
    uint16_t score[4] = {0};

    while (rounds <= 10 && !failed) {
        SIMON_SAYS(answer, rounds);
        uint16_t count = 0;

        for (uint32_t timer = 0; timer < 555; timer++) { // Time to input the guess until game over
            if (!DEBOUNCE_BUTTON(GPIOB, 9) && answer[count] == 0) {
                GPIOA->ODR |= (1 << 0);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 0);
                count++;
            } else if (!DEBOUNCE_BUTTON(GPIOB, 8) && answer[count] == 1) {
                GPIOA->ODR |= (1 << 1);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 1);
                count++;
            } else if (!DEBOUNCE_BUTTON(GPIOB, 6) && answer[count] == 2) {
                GPIOA->ODR |= (1 << 4);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 4);
                count++;
            } else if (!DEBOUNCE_BUTTON(GPIOB, 4) && answer[count] == 3) {
                GPIOB->ODR |= (1 << 0);
                PATTERN_DELAY();
                GPIOB->ODR &= ~(1 << 0);
                count++;
            } else if (
                (answer[count] != 0 && !DEBOUNCE_BUTTON(GPIOB, 9)) ||
                (answer[count] != 1 && !DEBOUNCE_BUTTON(GPIOB, 8)) ||
                (answer[count] != 2 && !DEBOUNCE_BUTTON(GPIOB, 6)) ||
                (answer[count] != 3 && !DEBOUNCE_BUTTON(GPIOB, 4))
            ) {
                failed = true;
                break;
            }

            if (count == rounds) { //new round trigger 
                SLOW_DELAY();
                break;
            }
			if (timer == 554) {
				failed = true;
				break;
			}
        }

        if (failed) break;
        rounds++;
    }
uint16_t start = 0;
while (1) {
	if (start == 0){
		PATTERN_DELAY();
		start = 1;
	}
	
    if (CHECK_AND_CLEAR()) {
        break;
    }
    if (rounds == 11 && !failed) {
		if (CHECK_AND_CLEAR()) {
			break;
		}
        GAME_WON_SEQ();
		if (CHECK_AND_CLEAR()) {
			break;
		}
    }
	else{
		if (CHECK_AND_CLEAR()) {
			break;
		}
		GAME_LOST_SEQ();
		if (CHECK_AND_CLEAR()) {
			break;
		}
	}

    SLOW_DELAY();
	if (CHECK_AND_CLEAR()) {
        break;
    }

    SCORE(rounds - 1, score);
	if (CHECK_AND_CLEAR()) {
        break; 
    }
    GAME_SCORE_SEQ(score);


}
rounds = 0;

}
