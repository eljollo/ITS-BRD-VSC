#include "../Inc/compression.h"
#include <math.h>
#include <LCD_general.h>

int scale = 12;
int box_width;
int box_height;

void compression_init(void)
{
    box_width = (int)ceil(1.0 / scale);
}