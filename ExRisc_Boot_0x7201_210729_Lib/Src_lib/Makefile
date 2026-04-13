GCCDIR		=	/cygdrive/c/eyenix/or32

OUTPUTDIR	=	../_Prj_cstm/
OBJDIR		=	obj/

#INCDIR		=	../Src
INCDIR		=	./

LIB_OUT		=	BOOT

#########################################################################
include ./config.mk

TARGET  =	lib$(LIB_OUT)

# order is important here:
SUBDIRS	=

LIB     =	$(OBJDIR)$(TARGET).o

ASMS    =	$(OBJDIR)reset.o


OBJS    =	$(OBJDIR)dev_cache.o
OBJS    +=	$(OBJDIR)dev_cpu.o

OBJS    +=	$(OBJDIR)BOOT_LIB_EN772.o
OBJS    +=	$(OBJDIR)BOOT_LIB_EN801.o

LIBS    =	$(LIB)

#########################################################################


#all: $(TARGET) clean
all: clean $(TARGET)

$(LIB):	$(ASMS) $(OBJS)
	@$(LD) -r -o $@ $(ASMS) $(OBJS)

#subdirs:
#	@for dir in $(SUBDIRS) ; do $(MAKE) -C $$dir || exit 1 ; done

$(TARGET): $(LIBS)
	@$(AR) rcv $(OUTPUTDIR)$@.a $(ASMS) $(OBJS)
	@echo " "
	@echo ".....Success Lib..... $(OUTPUTDIR)$@.a"
	@echo " "

dis:
	@$(OBJDUMP) -DSx $(OUTPUTDIR)$(TARGET).a > $(OUTPUTDIR)$(TARGET).dis
	@echo " "
	@echo ".....Create Dis..... $(OUTPUTDIR)$(TARGET).dis"


#depend dep:
#	@for dir in $(SUBDIRS) ; do $(MAKE) -C $$dir .depend ; done
#########################################################################

clean:
	@for dir in $(SUBDIRS); do make clean -C $$dir || exit 1 ; done
	@rm -f $(OBJS) $(ASMS) $(LIB) $(OUTPUTDIR)$(TARGET).or32 $(OUTPUTDIR)$(TARGET).a $(OUTPUTDIR)$(TARGET).dis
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
