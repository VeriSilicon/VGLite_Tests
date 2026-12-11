include ../../../Makefile.def
OUT = ../../../bin/tutorials
NAME = ui
SOURCES = main.c

LIBS += vg_lite vg_lite_util
CFLAGS += -I$(SDK_DIR)/inc -I../../../../util/resource
LDFLAGS += -L$(SDK_DIR)/drivers -L$(OUT) $(addprefix -l,$(LIBS))

all : $(OUT)/$(NAME) $(OUT)/icons
	@cp -f *.raw $(OUT)

clean :
	@rm -f $(OUT)/$(NAME) $(OUT)/icons

$(OUT) :
	@mkdir -p $(OUT)

$(OUT)/icons : icons
	@cp icons $@ -rf

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
