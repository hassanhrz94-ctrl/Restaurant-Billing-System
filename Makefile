# ============================================================================
# FOOD CORNER - RESTAURANT BILLING SYSTEM
# Makefile for GCC / MinGW / Windows / Linux
# ============================================================================

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude
TARGET = food_corner.exe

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
	@rm -f $(OBJS) $(TARGET) food_corner
	@echo Cleaned build artifacts.
