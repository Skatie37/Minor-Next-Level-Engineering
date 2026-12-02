#include <st7789.h>

static uint8_t dma_buf[DMA_BUF_SIZE];

static void ST7789_WriteCommand(uint8_t cmd)
{
	ST7789_DC_Clr();
	ST7789_Select();
	HAL_SPI_Transmit(&ST7789_SPI_PORT, &cmd, 1, HAL_MAX_DELAY);
	while (__HAL_SPI_GET_FLAG(&ST7789_SPI_PORT, SPI_FLAG_BSY));
	ST7789_UnSelect();
}

static void ST7789_WriteData(uint8_t *buff, size_t buff_size)
{
	ST7789_DC_Set();
	ST7789_Select();
	while (buff_size > 0) {
		uint16_t chunk_size = buff_size > 65535 ? 65535 : buff_size;
		#ifdef USE_DMA
			if (chunk_size >= 16) {
				HAL_SPI_Transmit_DMA(&ST7789_SPI_PORT, buff, chunk_size);
				while (HAL_SPI_GetState(&ST7789_SPI_PORT) != HAL_SPI_STATE_READY);
			} else {
				HAL_SPI_Transmit(&ST7789_SPI_PORT, buff, chunk_size, HAL_MAX_DELAY);
			}
		#else
			HAL_SPI_Transmit(&ST7789_SPI_PORT, buff, chunk_size, HAL_MAX_DELAY);
		#endif
		buff += chunk_size;
		buff_size -= chunk_size;
	}
	while (__HAL_SPI_GET_FLAG(&ST7789_SPI_PORT, SPI_FLAG_BSY));
	ST7789_UnSelect();
}


static void ST7789_WriteSmallData(uint8_t data)
{
	ST7789_DC_Set();
	ST7789_Select();
	HAL_SPI_Transmit(&ST7789_SPI_PORT, &data, 1, HAL_MAX_DELAY);
	while (__HAL_SPI_GET_FLAG(&ST7789_SPI_PORT, SPI_FLAG_BSY));
	ST7789_UnSelect();
}

void ST7789_SetRotation(uint8_t m)
{
	ST7789_WriteCommand(ST7789_MADCTL);
	switch (m) {
	case 0: // Portrait (240x320)
		ST7789_WriteSmallData(ST7789_MADCTL_MY | ST7789_MADCTL_MV | ST7789_MADCTL_RGB);
		break;
	case 1: // Landscape (320x240)
		ST7789_WriteSmallData(ST7789_MADCTL_MX | ST7789_MADCTL_MY | ST7789_MADCTL_MV | ST7789_MADCTL_RGB);
		break;
	case 2: // Portrait flipped (240x320)
		ST7789_WriteSmallData(ST7789_MADCTL_MY | ST7789_MADCTL_RGB);
		break;
	case 3: // Landscape flipped (320x240)
		ST7789_WriteSmallData(ST7789_MADCTL_MX | ST7789_MADCTL_MY | ST7789_MADCTL_MV | ST7789_MADCTL_RGB);
		break;
	default:
		break;
	}
}

static void ST7789_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
	uint16_t x_start = x0 + X_SHIFT, x_end = x1 + X_SHIFT;
	uint16_t y_start = y0 + Y_SHIFT, y_end = y1 + Y_SHIFT;

	ST7789_WriteCommand(ST7789_CASET);
	{
		uint8_t data[] = {x_start >> 8, x_start & 0xFF, x_end >> 8, x_end & 0xFF};
		ST7789_WriteData(data, sizeof(data));
	}

	ST7789_WriteCommand(ST7789_RASET);
	{
		uint8_t data[] = {y_start >> 8, y_start & 0xFF, y_end >> 8, y_end & 0xFF};
		ST7789_WriteData(data, sizeof(data));
	}

	ST7789_WriteCommand(ST7789_RAMWR);
}

void ST7789_Init(void)
{
	// Ensure SD card is deselected & board power rails are enabled
	HAL_GPIO_WritePin(SD_CS_GPIO_Port, SD_CS_Pin, GPIO_PIN_SET);
	ST7789_UnSelect();
	HAL_GPIO_WritePin(Device_Power_EN_GPIO_Port, Device_Power_EN_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN_5V_1_GPIO_Port, EN_5V_1_Pin, GPIO_PIN_SET);
	HAL_Delay(100);

	// Hardware Reset
	ST7789_RST_Clr();
	HAL_Delay(50);
	ST7789_RST_Set();
	HAL_Delay(120);

	// Universal MIPI DCS Init (works cleanly on ILI9341 & ST7789)
	ST7789_WriteCommand(ST7789_SWRESET);
	HAL_Delay(120);

	ST7789_WriteCommand(ST7789_COLMOD);
	ST7789_WriteSmallData(ST7789_COLOR_MODE_16bit);

	ST7789_SetRotation(ST7789_ROTATION);

	ST7789_WriteCommand(ST7789_INVOFF);
	ST7789_WriteCommand(ST7789_SLPOUT);
	HAL_Delay(120);
	ST7789_WriteCommand(ST7789_NORON);
	ST7789_WriteCommand(ST7789_DISPON);
	HAL_Delay(50);

	ST7789_Fill_Color(BLACK);
}

void ST7789_Fill(uint16_t xSta, uint16_t ySta, uint16_t xEnd, uint16_t yEnd, uint16_t color)
{
	if ((xEnd >= ST7789_WIDTH) || (yEnd >= ST7789_HEIGHT)) return;
	if ((xSta > xEnd) || (ySta > yEnd)) return;

	ST7789_SetAddressWindow(xSta, ySta, xEnd, yEnd);

	uint32_t total_bytes = (uint32_t)(xEnd - xSta + 1) * (yEnd - ySta + 1) * 2;
	ST7789_DC_Set();
	ST7789_Select();

	#ifdef USE_DMA
		uint16_t fill_len = (total_bytes > DMA_BUF_SIZE) ? DMA_BUF_SIZE : total_bytes;
		for (uint16_t i = 0; i < fill_len; i += 2) {
			dma_buf[i]     = color >> 8;
			dma_buf[i + 1] = color & 0xFF;
		}
		while (total_bytes > 0) {
			uint16_t send_len = (total_bytes > DMA_BUF_SIZE) ? DMA_BUF_SIZE : total_bytes;
			if (send_len >= 16) {
				HAL_SPI_Transmit_DMA(&ST7789_SPI_PORT, dma_buf, send_len);
				while (HAL_SPI_GetState(&ST7789_SPI_PORT) != HAL_SPI_STATE_READY);
			} else {
				HAL_SPI_Transmit(&ST7789_SPI_PORT, dma_buf, send_len, HAL_MAX_DELAY);
			}
			total_bytes -= send_len;
		}
	#else
		uint8_t chunk[64];
		for (int i = 0; i < 64; i += 2) {
			chunk[i]     = color >> 8;
			chunk[i + 1] = color & 0xFF;
		}
		while (total_bytes > 0) {
			uint16_t send_len = (total_bytes > sizeof(chunk)) ? sizeof(chunk) : total_bytes;
			HAL_SPI_Transmit(&ST7789_SPI_PORT, chunk, send_len, HAL_MAX_DELAY);
			total_bytes -= send_len;
		}
	#endif

	while (__HAL_SPI_GET_FLAG(&ST7789_SPI_PORT, SPI_FLAG_BSY));
	ST7789_UnSelect();
}


void ST7789_Fill_Color(uint16_t color)
{
	ST7789_Fill(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1, color);
}

void ST7789_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
	if ((x >= ST7789_WIDTH) || (y >= ST7789_HEIGHT)) return;
	ST7789_SetAddressWindow(x, y, x, y);
	uint8_t data[] = {color >> 8, color & 0xFF};
	ST7789_WriteData(data, sizeof(data));
}

void ST7789_DrawPixel_4px(uint16_t x, uint16_t y, uint16_t color)
{
	if ((x == 0) || (x >= ST7789_WIDTH) || (y == 0) || (y >= ST7789_HEIGHT)) return;
	ST7789_Fill(x - 1, y - 1, x + 1, y + 1, color);
}

void ST7789_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
	uint16_t swap;
	uint16_t steep = ABS(y1 - y0) > ABS(x1 - x0);
	if (steep) {
		swap = x0; x0 = y0; y0 = swap;
		swap = x1; x1 = y1; y1 = swap;
	}
	if (x0 > x1) {
		swap = x0; x0 = x1; x1 = swap;
		swap = y0; y0 = y1; y1 = swap;
	}
	int16_t dx = x1 - x0;
	int16_t dy = ABS(y1 - y0);
	int16_t err = dx / 2;
	int16_t ystep = (y0 < y1) ? 1 : -1;

	for (; x0 <= x1; x0++) {
		if (steep) ST7789_DrawPixel(y0, x0, color);
		else       ST7789_DrawPixel(x0, y0, color);
		err -= dy;
		if (err < 0) {
			y0 += ystep;
			err += dx;
		}
	}
}

void ST7789_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
	ST7789_DrawLine(x1, y1, x2, y1, color);
	ST7789_DrawLine(x1, y1, x1, y2, color);
	ST7789_DrawLine(x1, y2, x2, y2, color);
	ST7789_DrawLine(x2, y1, x2, y2, color);
}

void ST7789_DrawCircle(uint16_t x0, uint16_t y0, uint8_t r, uint16_t color)
{
	int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
	ST7789_DrawPixel(x0, y0 + r, color);
	ST7789_DrawPixel(x0, y0 - r, color);
	ST7789_DrawPixel(x0 + r, y0, color);
	ST7789_DrawPixel(x0 - r, y0, color);

	while (x < y) {
		if (f >= 0) { y--; ddF_y += 2; f += ddF_y; }
		x++; ddF_x += 2; f += ddF_x;
		ST7789_DrawPixel(x0 + x, y0 + y, color);
		ST7789_DrawPixel(x0 - x, y0 + y, color);
		ST7789_DrawPixel(x0 + x, y0 - y, color);
		ST7789_DrawPixel(x0 - x, y0 - y, color);
		ST7789_DrawPixel(x0 + y, y0 + x, color);
		ST7789_DrawPixel(x0 - y, y0 + x, color);
		ST7789_DrawPixel(x0 + y, y0 - x, color);
		ST7789_DrawPixel(x0 - y, y0 - x, color);
	}
}

void ST7789_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *data)
{
	if ((x >= ST7789_WIDTH) || (y >= ST7789_HEIGHT)) return;
	if ((x + w - 1) >= ST7789_WIDTH) return;
	if ((y + h - 1) >= ST7789_HEIGHT) return;

	ST7789_SetAddressWindow(x, y, x + w - 1, y + h - 1);
	ST7789_WriteData((uint8_t *)data, sizeof(uint16_t) * w * h);
}

void ST7789_InvertColors(uint8_t invert)
{
	ST7789_WriteCommand(invert ? 0x21 : 0x20);
}

void ST7789_WriteChar(uint16_t x, uint16_t y, char ch, FontDef font, uint16_t color, uint16_t bgcolor)
{
	if ((ch < 32) || (ch > 126)) return;
	if ((x + font.width > ST7789_WIDTH) || (y + font.height > ST7789_HEIGHT)) return;

	ST7789_SetAddressWindow(x, y, x + font.width - 1, y + font.height - 1);

	uint8_t fg_hi = color >> 8, fg_lo = color & 0xFF;
	uint8_t bg_hi = bgcolor >> 8, bg_lo = bgcolor & 0xFF;

	ST7789_DC_Set();
	ST7789_Select();

	#ifdef USE_DMA
		uint16_t idx = 0;
		for (uint32_t i = 0; i < font.height; i++) {
			uint16_t b = font.data[(ch - 32) * font.height + i];
			for (uint32_t j = 0; j < font.width; j++) {
				if ((b << j) & 0x8000) {
					dma_buf[idx++] = fg_hi;
					dma_buf[idx++] = fg_lo;
				} else {
					dma_buf[idx++] = bg_hi;
					dma_buf[idx++] = bg_lo;
				}
			}
		}
		HAL_SPI_Transmit_DMA(&ST7789_SPI_PORT, dma_buf, idx);
		while (HAL_SPI_GetState(&ST7789_SPI_PORT) != HAL_SPI_STATE_READY);
	#else
		uint8_t row_buf[64];
		for (uint32_t i = 0; i < font.height; i++) {
			uint16_t b = font.data[(ch - 32) * font.height + i];
			uint16_t idx = 0;
			for (uint32_t j = 0; j < font.width; j++) {
				if ((b << j) & 0x8000) {
					row_buf[idx++] = fg_hi;
					row_buf[idx++] = fg_lo;
				} else {
					row_buf[idx++] = bg_hi;
					row_buf[idx++] = bg_lo;
				}
			}
			HAL_SPI_Transmit(&ST7789_SPI_PORT, row_buf, idx, HAL_MAX_DELAY);
		}
	#endif

	while (__HAL_SPI_GET_FLAG(&ST7789_SPI_PORT, SPI_FLAG_BSY));
	ST7789_UnSelect();
}


void ST7789_WriteString(uint16_t x, uint16_t y, const char *str, FontDef font, uint16_t color, uint16_t bgcolor)
{
	while (*str) {
		if (x + font.width > ST7789_WIDTH) {
			x = 0;
			y += font.height;
			if (y + font.height > ST7789_HEIGHT) break;
			if (*str == ' ') {
				str++;
				continue;
			}
		}
		ST7789_WriteChar(x, y, *str, font, color, bgcolor);
		x += font.width;
		str++;
	}
}

void ST7789_DrawFilledRectangle(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
	if ((w == 0) || (h == 0)) return;
	if (x >= ST7789_WIDTH || y >= ST7789_HEIGHT) return;
	if ((x + w) > ST7789_WIDTH) w = ST7789_WIDTH - x;
	if ((y + h) > ST7789_HEIGHT) h = ST7789_HEIGHT - y;

	ST7789_Fill(x, y, x + w - 1, y + h - 1, color);
}

void ST7789_DrawTriangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint16_t color)
{
	ST7789_DrawLine(x1, y1, x2, y2, color);
	ST7789_DrawLine(x2, y2, x3, y3, color);
	ST7789_DrawLine(x3, y3, x1, y1, color);
}

void ST7789_DrawFilledTriangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint16_t color)
{
	int16_t deltax = ABS(x2 - x1), deltay = ABS(y2 - y1);
	int16_t x = x1, y = y1, xinc1, xinc2, yinc1, yinc2, den, num, numadd, numpixels;

	xinc1 = xinc2 = (x2 >= x1) ? 1 : -1;
	yinc1 = yinc2 = (y2 >= y1) ? 1 : -1;

	if (deltax >= deltay) {
		xinc1 = 0; yinc2 = 0; den = deltax; num = deltax / 2; numadd = deltay; numpixels = deltax;
	} else {
		xinc2 = 0; yinc1 = 0; den = deltay; num = deltay / 2; numadd = deltax; numpixels = deltay;
	}

	for (int16_t curpixel = 0; curpixel <= numpixels; curpixel++) {
		ST7789_DrawLine(x, y, x3, y3, color);
		num += numadd;
		if (num >= den) { num -= den; x += xinc1; y += yinc1; }
		x += xinc2;
		y += yinc2;
	}
}

void ST7789_DrawFilledCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
	int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
	ST7789_DrawPixel(x0, y0 + r, color);
	ST7789_DrawPixel(x0, y0 - r, color);
	ST7789_DrawPixel(x0 + r, y0, color);
	ST7789_DrawPixel(x0 - r, y0, color);
	ST7789_DrawLine(x0 - r, y0, x0 + r, y0, color);

	while (x < y) {
		if (f >= 0) { y--; ddF_y += 2; f += ddF_y; }
		x++; ddF_x += 2; f += ddF_x;
		ST7789_DrawLine(x0 - x, y0 + y, x0 + x, y0 + y, color);
		ST7789_DrawLine(x0 + x, y0 - y, x0 - x, y0 - y, color);
		ST7789_DrawLine(x0 + y, y0 + x, x0 - y, y0 + x, color);
		ST7789_DrawLine(x0 + y, y0 - x, x0 - y, y0 - x, color);
	}
}

void ST7789_TearEffect(uint8_t tear)
{
	ST7789_WriteCommand(tear ? 0x35 : 0x34);
}

void ST7789_Test(void)
{
	ST7789_Fill_Color(WHITE);
	HAL_Delay(500);
//	ST7789_WriteString(10, 20, "Koffietijd!", Font_16x26, RED, WHITE);
	ST7789_WriteString(10, 60, "Hello Steve!", Font_11x18, BLUE, WHITE);
	ST7789_WriteString(10, 90, "240x320 Sharp!", Font_7x10, GREEN, BLACK);
	HAL_Delay(1500);
}
