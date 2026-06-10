include ../Makefile.def

OUT = ./bin
NAME = libvg_lite_util.so
SOURCES = \
	load_png.c save_png.c fbdev.c vg_lite_util.c \
	$(wildcard libpng-1.6.1/*.c) \
	$(wildcard zlib-1.2.7/*.c)

CFLAGS += -I$(SDK_DIR)/inc -I. -I../../de_gl/build/sdk/include -I$(SDK_DIR)/include -I$(SDK_DIR)/include/VGLite

CFLAGS += -I../../de_gl/GLLiteDrv/libGLESv3/include/glcore \
          -I../../de_gl/hal/inc \
          -I../../de_gl/hal/user \
          -I../../de_gl/hal/os/linux/user \
          -I../../de_gl/hal/inc/shared/ \
          -I../../de_gl/compiler/libVSC/include \
          -I../../de_gl/sdk/inc

CFLAGS += -I../port
CFLAGS += -Ilibpng-1.6.1 -Izlib-1.2.7
CFLAGS += -DHAVE_FBDEV

LIBS += vg_lite Port m

ifeq ($(VG_GL_SURPPORT_UTIL), 1)
LIBS += GLESv2
endif

LDFLAGS += -L$(SDK_DIR)/drivers -L../port/bin -L../../de_gl/build/sdk/drivers -L$(OUT) $(addprefix -l,$(LIBS))
LDFLAGS += -fPIC -shared  -Wl,-z,defs

all : $(OUT)/$(NAME)

clean :
	@rm -f $(OUT)/$(NAME)

$(OUT) :
	@mkdir $(OUT)

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@cp -vr $(OUT)/$(NAME) ../bin
