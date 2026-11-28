#
# This file and its contents are supplied under the terms of the
# Common Development and Distribution License ("CDDL"), version 1.0.
# You may only use this file in accordance with the terms of version
# 1.0 of the CDDL.
#
# A full copy of the text of the CDDL should have accompanied this
# source.  A copy of the CDDL is also available via the Internet at
# http://www.illumos.org/license/CDDL.
#

#
# Builds libusbhid on illumos.  The upstream Makefile needs FreeBSD's
# bsd.lib.mk; this one builds the same library (SHLIB_MAJOR 4) from the
# same sources, without descr_compat.c (FreeBSD 7 ioctls).
#

SHLIB_MAJOR =	4
LIB =		libusbhid.so.$(SHLIB_MAJOR)
OBJS =		descr.o parse.o usage.o data.o

INSTALL ?=	/usr/bin/ginstall
LIBDIR ?=	/usr/lib
INCDIR ?=	/usr/include
MANDIR ?=	/usr/share/man
MISCDIR ?=	/usr/share/misc

all: $(LIB)

%.o: %.c usbhid.h usbvar.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(LIB): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -shared -Wl,-h,$(LIB) -Wl,-z,defs \
	    -o $@ $(OBJS) -lc

install: all
	$(INSTALL) -d $(DESTDIR)$(LIBDIR) $(DESTDIR)$(INCDIR) \
	    $(DESTDIR)$(MANDIR)/man3 $(DESTDIR)$(MISCDIR)
	$(INSTALL) -m 0755 $(LIB) $(DESTDIR)$(LIBDIR)/$(LIB)
	ln -sf $(LIB) $(DESTDIR)$(LIBDIR)/libusbhid.so
	$(INSTALL) -m 0644 usbhid.h $(DESTDIR)$(INCDIR)/usbhid.h
	$(INSTALL) -m 0644 usbhid.3 $(DESTDIR)$(MANDIR)/man3/usbhid.3
	$(INSTALL) -m 0644 usb_hid_usages $(DESTDIR)$(MISCDIR)/usb_hid_usages

# hidparse.c (the component's test/) decodes joystick reports with the
# library just built
check: $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -I. -o hidparse hidparse.c $(LIB)
	LD_LIBRARY_PATH=. ./hidparse

clean:
	rm -f $(OBJS) $(LIB) hidparse

.PHONY: all install check clean
