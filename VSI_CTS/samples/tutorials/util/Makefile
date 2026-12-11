SDK_DIR ?= `pwd`/../build.s2c/sdk
.phony: install clean

include ./Makefile.def

clean :
	@$(MAKE) -C ./resource clean
	@@$(MAKE) -C ./port clean gcdSTATIC_LINK=$(gcdSTATIC_LINK)
	@rm -rf ./bin

install :
	@mkdir ./bin
	@$(MAKE) -C ./port gcdSTATIC_LINK=$(gcdSTATIC_LINK)
	@$(MAKE) -C ./resource
	@mkdir -p $(SDK_DIR)/drivers
	@cp -vrf ./bin/* $(SDK_DIR)/drivers

