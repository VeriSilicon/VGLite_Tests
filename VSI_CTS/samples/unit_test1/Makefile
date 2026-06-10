include ../../Makefile.def

OUT = ../../bin
NAME = unit_test1
SOURCES = ./src/main.c \
          ./src/Common.c \
          ./src/util.c         \
          ./src/Cases/Api.c \
          ./src/Cases/Gradient.c  \
          ./src/Cases/Matrix.c \
          ./src/Cases/Pattern.c \
          ./src/Cases/Memory.c \

LIBS += vg_lite vg_lite_util
CFLAGS += -I$(SDK_DIR)/inc -I../../../util/resource
CFLAGS += -D__LINUX__
LDFLAGS += -L$(SDK_DIR)/drivers -L$(OUT) $(addprefix -l,$(LIBS))

all : $(OUT)/$(NAME)
	@cp -f *.raw $(OUT)

clean :
	@rm -f $(OUT)/$(NAME)

$(OUT) :
	@mkdir $(OUT)

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
