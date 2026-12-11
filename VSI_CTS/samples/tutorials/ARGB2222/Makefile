include ../../../Makefile.def
OUT = ../../../bin/tutorials
NAME = ARGB2222
SOURCES = ARGB2222.c

LIBS += vg_lite vg_lite_util
CFLAGS += -I$(SDK_DIR)/inc -I../../../../util/resource
LDFLAGS += -L$(SDK_DIR)/drivers -L$(OUT) $(addprefix -l,$(LIBS))

all : $(OUT)/ARGB2222

clean :
	@rm -f $(OUT)/$(NAME)

$(OUT) :
	@mkdir -p $(OUT)

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
