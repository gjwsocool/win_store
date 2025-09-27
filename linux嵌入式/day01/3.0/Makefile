#定义变量
BIN=led.bin
ELF=led.elf
OBJ=led.o main.o

CROSS_COMPILE=arm-cortex_a9-linux-gnueabi-
CC=$(CROSS_COMPILE)gcc
LD=$(CROSS_COMPILE)ld
OBJCOPY=$(CROSS_COMPILE)objcopy
CP=cp

CFLAGS=-nostdlib -c -o
LDFLAGS=-nostartfiles -nostdlib -Ttext=0x46000000 -Tled.lds

INSTALL_PATH=/tftpboot

#制定编译规则
$(BIN):$(ELF)
	@echo "start compile...."
	@$(OBJCOPY) -O binary $(ELF) $(BIN)
	@$(CP) $(BIN) $(INSTALL_PATH)
	@echo "compile over...."

$(ELF):$(OBJ)
	@$(LD) $(LDFLAGS) -o $(ELF) $(OBJ)

%.o:%.c
	@$(CC) $(CFLAGS) $@ $<

#伪目标
clean:
	@rm $(BIN) $(ELF) $(OBJ)
	@echo "remove over"
