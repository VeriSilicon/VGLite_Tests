include ../Makefile.def

OUT = ./bin
NAME = libvg_lite_util.so
SOURCES = \
	load_png.c save_png.c fbdev.c vg_lite_util.c \
	$(wildcard libpng-1.6.1/*.c) \
	$(wildcard zlib-1.2.7/*.c)

CFLAGS += -I$(SDK_DIR)/inc -I. -I../../GLLite_driver/build/sdk/include -I$(SDK_DIR)/include -I$(SDK_DIR)/include/VGLite

CFLAGS += -I../../GLLite_driver/GLLiteDrv/libGLESv3/include/glcore \
          -I../../GLLite_driver/hal/inc \
          -I../../GLLite_driver/hal/user \
          -I../../GLLite_driver/hal/os/linux/user \
          -I../../GLLite_driver/hal/inc/shared/ \
          -I../../GLLite_driver/compiler/libVSC/include \
          -I../../GLLite_driver/sdk/inc

CFLAGS += -I../port
CFLAGS += -Ilibpng-1.6.1 -Izlib-1.2.7
CFLAGS += -DHAVE_FBDEV

# dlopen/dlsym resolve the GL helpers at run time; no GL library is linked
# here, so GL-free consumers never pull one in through this library.
LIBS += vg_lite Port m dl

LDFLAGS += -L$(SDK_DIR)/drivers -L../port/bin -L../../GLLite_driver/build/sdk/drivers -L$(OUT) $(addprefix -l,$(LIBS))
LDFLAGS += -fPIC -shared  -Wl,-z,defs

ifeq ($(LINUX_EMULATOR), 1)
	CFLAGS += -m32 -DEMULATOR
	LDFLAGS += -m32
endif

all : $(OUT)/$(NAME)

clean :
	@rm -f $(OUT)/$(NAME)

$(OUT) :
	@mkdir $(OUT)

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@cp -vr $(OUT)/$(NAME) ../bin
