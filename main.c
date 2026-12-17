#include "gd32vf103.h"
#include "drivers.h"
#include "lcd.h"
#include "video.h"            // inkludera i exakt en .c-fil

#define W 80
#define H 60
#define X0 ((LCD_W - W)/2)
#define Y0 ((LCD_H - H)/2)

static unsigned char img[W*H];
static unsigned char prev[W*H];            // vad som redan ritats (börjar svart)
static const unsigned char *pos = video;

static void decode_frame(void) {
    int i = 0, color = 0;
    while (i < W*H) {
        int run = *pos++;
        while (run--) img[i++] = color;
        color ^= 1;
    }
}

static void draw_frame(void) {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int i = y*W + x;
            if (img[i] != prev[i]) {
                LCD_DrawPoint(X0 + x, Y0 + y, img[i] ? WHITE : BLACK);
                prev[i] = img[i];
            }
        }
    LCD_Wait_On_Queue();                   // töm kön så hela rutan syns
}

int main(void) {
    t5omsi();
    Lcd_Init();
    LCD_Clear(BLACK);

    int tick = 0;
    while (1) {
        if (!t5expq()) { LCD_WR_Queue(); continue; }
        if (++tick < 33) continue;
        tick = 0;
        decode_frame();
        draw_frame();
        if (pos >= video + VIDEO_LEN) pos = video;   // loopa
    }
}