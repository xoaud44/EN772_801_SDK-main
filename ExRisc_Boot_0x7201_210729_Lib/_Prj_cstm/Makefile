GCCDIR		=	/cygdrive/c/eyenix/or32

OUTPUTDIR	=	output/
OBJDIR		=	obj/

#########################################################################
include ./config.mk

TARGET  =	ExRisc_Boot

# order is important here:
SUBDIRS	=

LIB     =	$(OBJDIR)$(TARGET).o

ASMS    =

OBJS	=	$(OBJDIR)boot_main.o
OBJS	+=	$(OBJDIR)boot_flash.o
OBJS	+=	$(OBJDIR)boot_gpio.o
OBJS	+=	$(OBJDIR)boot_uart.o
OBJS	+=	$(OBJDIR)boot_timer.o
OBJS	+=	$(OBJDIR)boot_twi.o
OBJS	+=	$(OBJDIR)boot_adc.o
OBJS	+=	$(OBJDIR)boot_irq.o
OBJS	+=	$(OBJDIR)boot_util.o
OBJS	+=	$(OBJDIR)boot_download.o

LIBS    =	$(LIB)

#########################################################################


#all: $(TARGET) clean
all: clean $(TARGET)
#all: $(TARGET)

$(LIB):	$(ASMS) $(OBJS)
	@$(LD) -r -o $@ $(ASMS) $(OBJS)

#subdirs:
#	@for dir in $(SUBDIRS) ; do $(MAKE) -C $$dir || exit 1 ; done

$(TARGET): $(LIBS)
	@$(LD) -T ./mem.ld $(LIBS) -o $(OUTPUTDIR)$@.or32 $(GCC_LIB_OPTS)
	@$(OBJCOPY) -O binary $(OUTPUTDIR)$@.or32 $(OUTPUTDIR)$@.bin
#	@cp $@.or32 $(PRJDIR)/$@.or32
#	@cp $@.bin $(PRJDIR)/$@.bin
	@echo " "
	@echo ".....Success Main..... $(OUTPUTDIR)$@.bin: `cat $(OUTPUTDIR)$@.bin | wc -c` bytes"
	@echo " "
	@$(BINSIZE) $(OUTPUTDIR)$@.or32

dis:
#	@./bin2hex.exe $(OUTPUTDIR)$(TARGET).bin 1 -size_word > $(OUTPUTDIR)$(TARGET).hex
	@$(OBJDUMP) -DSx $(OUTPUTDIR)$(TARGET).or32 > $(OUTPUTDIR)$(TARGET).dis
	@echo " "
	@echo ".....Create Dis..... $(OUTPUTDIR)$(TARGET).dis"


#depend dep:
#	@for dir in $(SUBDIRS) ; do $(MAKE) -C $$dir .depend ; done
#########################################################################

clean:
	@for dir in $(SUBDIRS); do make clean -C $$dir || exit 1 ; done
	@rm -f $(OBJS) $(ASMS) $(LIB) $(OUTPUTDIR)$(TARGET).or32 $(OUTPUTDIR)$(TARGET).bin $(OUTPUTDIR)$(TARGET).dis
	@rm -f ./output/*.hex
	@rm -f System.map

#distclean: clean
#	find . -type f \
#		\( -name .depend -o -name '*.srec' -o -name '*.bin' \
#		-o -name '*.pdf' \) \
#		-print | xargs rm -f
#	rm -f $(OBJS) *.bak tags TAGS
#	rm -fr *.*~

#########################################################################
