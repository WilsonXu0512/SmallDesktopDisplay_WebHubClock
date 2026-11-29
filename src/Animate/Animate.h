#ifndef ANIMATE_h
#define ANIMATE_h

#include <stdint.h>
#include <stdbool.h>

void imgAnim(const uint8_t **Animate_value, uint32_t *Animate_size); //动画函数
bool setAnimation(uint8_t choice);  // 0=关闭 1=太空人 2=胡桃 3=初音未来
uint8_t getAnimation();
uint8_t animationCount();

#endif
