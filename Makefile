# ============================================================================
# FOOD CORNER - RESTAURANT BILLING SYSTEM
# Portable Makefile for Windows (MinGW), Linux, and macOS
# ============================================================================

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude

ifeq ($(OS),Windows_NT)
    TARGET = food_corner.exe
else
    TARGET = food_corner
endif

SRCS = src/main.c \
       src/menu.c \
       src/food.c \
       src/order.c \
       src/billing.c \
       src/payment.c \
       src/receipt.c \
       src/report.c

OBJS = $(SRCS:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)
	@echo ==============================================================
	@echo Build complete: $(TARGET) generated successfully!
	@echo ==============================================================

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	@rm -f $(OBJS) food_corner food_corner.exe 2>/dev/null || del /Q /F $(OBJS) food_corner food_corner.exe 2>nul || true
	@echo Cleaned build artifacts.
