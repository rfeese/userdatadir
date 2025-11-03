.PHONY: install clean

libuserdatadir.a: userdatadir.o
	ar cr $@ userdatadir.o

install: libuserdatadir.a userdatadir.h
	cp libuserdatadir.a $(DESTDIR)/lib/
	cp userdatadir.h $(DESTDIR)/include/

clean:
	- rm *.a
	- rm *.o
