#include "Animate.h"
#include "config.h"

#include <stddef.h>

// All three animation resources are compiled into the firmware so the user can
// switch animation at runtime from the web admin page. Total PROGMEM cost is
// about 102 KB, well within the ESP8266 application partition.
#include "img/astronaut.h"
#include "img/hutao.h"
#include "img/miku.h"

namespace
{
struct AnimationResource
{
  const uint8_t *const *frames;
  const uint32_t *sizes;
  size_t frameCount;
};

const AnimationResource kAnimations[] = {
    {nullptr, nullptr, 0}, // 0 = disabled
    {astronaut, astronaut_size, sizeof(astronaut) / sizeof(astronaut[0])},
    {hutao, hutao_size, sizeof(hutao) / sizeof(hutao[0])},
    {miku, miku_size, sizeof(miku) / sizeof(miku[0])},
};

constexpr size_t kAnimationCount = sizeof(kAnimations) / sizeof(kAnimations[0]);
uint8_t currentAnimation = ANIMATION_CHOICE;
size_t animationFrameIndex = 0;
} // namespace

bool setAnimation(uint8_t choice)
{
  if (choice >= kAnimationCount)
    return false;
  if (choice != currentAnimation)
  {
    currentAnimation = choice;
    animationFrameIndex = 0;
  }
  return true;
}

uint8_t getAnimation()
{
  return currentAnimation;
}

uint8_t animationCount()
{
  return static_cast<uint8_t>(kAnimationCount);
}

void imgAnim(const uint8_t **Animate_value, uint32_t *Animate_size)
{
  if (Animate_value == nullptr || Animate_size == nullptr)
    return;

  const AnimationResource &res = kAnimations[currentAnimation];
  if (res.frameCount == 0)
  {
    *Animate_value = nullptr;
    *Animate_size = 0;
    return;
  }

  *Animate_value = static_cast<const uint8_t *>(pgm_read_ptr(&res.frames[animationFrameIndex]));
  *Animate_size = pgm_read_dword(&res.sizes[animationFrameIndex]);
  animationFrameIndex = (animationFrameIndex + 1U) % res.frameCount;
}
