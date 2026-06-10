SDK_DIR ?= `pwd`/../build.s2c/sdk
.phony: install clean

include ./Makefile.def

clean :
	@$(MAKE) -C ./resource clean
	@@$(MAKE) -C ./port clean
	@rm -rf ./bin

install :
	@mkdir ./bin
	@$(MAKE) -C ./port
	@$(MAKE) -C ./resource
	@mkdir -p $(SDK_DIR)/drivers
	@cp -vrf ./bin/* $(SDK_DIR)/drivers

