obj-m := hello1.o hello2.o

# III. Додаємо налагоджувальну інформацію (-g)
ccflags-y += -I$(src)/inc -g -DDEBUG

KDIR = /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
