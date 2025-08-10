# Author: Pavlo Nykolyn
# compiler compilation and its flags
CC = gcc
override CFLAGS += -Wall
# object files
objects = modbus_test.o modbus.o\
          util_byte.o
# search paths
# internal paths
src-paths = src-modbus $\
            src-utility-modules
header-paths = headers-modbus $\
               headers-utility-modules
# VPATH defines the absolute path for the standard library header files
VPATH = /usr/include
vpath %.c $(src-paths)
vpath %.h $(header-paths)
# folder of the executable
bin-path = bin
# folder of the object files
obj-path = obj
# search paths of the header files used in the recipes
searchPaths-headers-recipes = $(foreach aPath, $(header-paths),-iquote $(aPath))
searchPaths-obj-recipes = $(addprefix $(obj-path)/, $(objects))

.DELETE_ON_ERROR :
$(bin-path)/modbus_test : $(objects)
	$(CC) $(CFLAGS) -o $@ $(searchPaths-obj-recipes)
$(bin-path)/modbus_test : | $(bin-path)
$(bin-path) :
	-mkdir -p $@

# generating the object files
modbus_test.o : modbus_test.c $\
                modbus.h util_byte.h $\
                stdio.h
	$(CC) $(CFLAGS) $(searchPaths-headers-recipes) -o ./$(obj-path)/modbus_test.o -c $<
modbus.o : modbus.c $\
           modbus.h $\
           util_byte.h byte_defs.h byte.h $\
           boolean.h
	$(CC) $(CFLAGS) $(searchPaths-headers-recipes) -o ./$(obj-path)/modbus.o -c $<
util_byte.o : util_byte.c $\
              util_byte.h byte_defs.h byte.h
	$(CC) $(CFLAGS) $(searchPaths-headers-recipes) -o ./$(obj-path)/util_byte.o -c $<

$(objects) : | $(obj-path)
$(obj-path) :
	-mkdir -p $(obj-path)
.PHONY : clean
clean :
	@-rm -f -r $(bin-path)
	@-rm -f -r $(obj-path)
