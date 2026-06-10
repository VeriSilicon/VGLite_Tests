include ../Makefile.def

OUT = ./bin
NAME = libPort.so
SOURCES = linux/os_fs_port.cpp linux/os_mem_port.cpp linux/os_util_port.cpp 

CFLAGS += -I./

LDFLAGS += -L$(SDK_DIR)/drivers -L$(OUT) $(addprefix -l,$(LIBS))
LDFLAGS += -fPIC -shared  -Wl,-z,defs

install : $(OUT)/$(NAME)
	@-mkdir -p $(OUT)
	@-cp $(OUT)/$(NAME) ../bin

clean :
	@rm -rf $(OUT)

$(OUT) :
	@mkdir $(OUT)

$(OUT)/$(NAME) : $(OUT) $(SOURCES)
	@echo $(CXX) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@$(CXX) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)
	@cp -vr $(OUT)/$(NAME) ../bin
