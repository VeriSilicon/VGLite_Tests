include Makefile.def

OUT = ./bin
SOURCES = linux/os_fs_port.cpp linux/os_mem_port.cpp linux/os_util_port.cpp
OBJECTS = $(SOURCES:.cpp=.o)

CFLAGS += -I./ -fPIC

ifeq ($(gcdSTATIC_LINK),1)
  STATIC  := 1
  NAME    := libPort.a
else
  DYNAMIC := 1
  NAME    := libPort.so
endif

LDFLAGS += -L$(SDK_DIR)/drivers -L$(OUT) $(addprefix -l,$(LIBS))
LDFLAGS += -fPIC -shared  -Wl,-z,defs,--version-script=libPort.map

ifeq ($(LINUX_EMULATOR), 1)
	CFLAGS += -m32 -DEMULATOR
	LDFLAGS += -m32
endif

install : $(OUT)/$(NAME)
	@-mkdir -p $(OUT)
	@-cp $(OUT)/$(NAME) ../bin

clean :
	@rm -rf $(OUT) $(OBJECTS)

$(OUT) :
	@mkdir $(OUT)

linux/%.o : linux/%.cpp
	@$(CXX) -c $(CFLAGS) -o $@ $<

ifeq ($(DYNAMIC),1)
$(OUT)/$(NAME) : $(OUT) $(OBJECTS)
	@echo $(CXX) $(CFLAGS) -o $@ $(OBJECTS) $(LDFLAGS)
	@$(CXX) $(CFLAGS) -o $@ $(OBJECTS) $(LDFLAGS)
	@cp -vr $(OUT)/$(NAME) ../bin
endif

ifeq ($(STATIC),1)
$(OUT)/$(NAME) : $(OUT) $(OBJECTS)
	@$(AR) rcs $@ $(OBJECTS)
	@cp -vr $(OUT)/$(NAME) ../bin
endif
