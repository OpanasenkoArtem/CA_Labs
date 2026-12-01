ifneq ($(KERNELRELEASE),)
obj-m := hello1.o hello2.o
ccflags-y += -g -I$(src)/inc
else
KDIR ?= ~/repos/linux-stable

default:
	$(MAKE) -C $(KDIR) M=$$PWD
	cp hello1.ko hello1.ko.unstripped
	cp hello2.ko hello2.ko.unstripped
	$(CROSS_COMPILE)strip -g hello1.ko hello2.ko

clean:
	$(MAKE) -C $(KDIR) M=$$PWD clean
	rm -f *.unstripped

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$$PWD $@
endif
