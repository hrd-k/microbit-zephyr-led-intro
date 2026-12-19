#include <zephyr/kernel.h>
#include <zephyr/display/mb_display.h>

/* 0 = 消灯、1 = 点灯。真ん中を上の行へ移して試してみよう。 */
static const struct mb_image picture = MB_IMAGE(
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}
);

int main(void)
{
    struct mb_display *display = mb_display_get();

    mb_display_image(display, MB_DISPLAY_MODE_SINGLE,
                     SYS_FOREVER_MS, &picture, 1);
    return 0;
}
