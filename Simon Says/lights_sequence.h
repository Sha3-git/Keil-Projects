#ifndef LIGHTS_SEQUENCE_H
#define LIGHTS_SEQUENCE_H
#include <stdint.h>
#include <stdbool.h>

void BEGIN_SEQ();
void GAME_WON_SEQ();
void GAME_SCORE_SEQ(uint16_t* score);
bool CHECK_AND_CLEAR();
void GAME_LOST_SEQ();
#endif