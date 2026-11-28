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
# Copyright 2026 isoriano1968
#

BUILD_BITS=		64_and_32
BUILD_STYLE=		justmake

include ../../../make-rules/shared-macros.mk

COMPONENT_NAME=		libusbhid
COMPONENT_VERSION=	15.1.0
COMPONENT_SUMMARY=	USB HID report descriptor parsing library
COMPONENT_PROJECT_URL=	https://www.freebsd.org/
COMPONENT_FMRI=		system/library/usb/libusbhid
COMPONENT_CLASSIFICATION=	System/Libraries
COMPONENT_LICENSE=	BSD-2-Clause

#
# libusbhid is part of the FreeBSD base system and has no release of its
# own: take the files of the FreeBSD release tag as they are in git.
#
COMPONENT_SRC=		$(COMPONENT_NAME)-$(COMPONENT_VERSION)
FREEBSD_TAG=		release/$(COMPONENT_VERSION)
FREEBSD_RAW=		https://raw.githubusercontent.com/freebsd/freebsd-src/$(FREEBSD_TAG)

COMPONENT_ARCHIVE_1=	$(COMPONENT_SRC)-descr.c
COMPONENT_ARCHIVE_URL_1=	$(FREEBSD_RAW)/lib/libusbhid/descr.c
COMPONENT_ARCHIVE_HASH_1=	\
	sha256:56770dd55fca10cc3cba8ee9b4ccd536ce203a7ed7313c94f39cf2409a5485b1
COMPONENT_ARCHIVE_2=	$(COMPONENT_SRC)-parse.c
COMPONENT_ARCHIVE_URL_2=	$(FREEBSD_RAW)/lib/libusbhid/parse.c
COMPONENT_ARCHIVE_HASH_2=	\
	sha256:1daff8e21b2dc78623fcc04927fb98f9127f1526030664aeade2b8469f2fecf4
COMPONENT_ARCHIVE_3=	$(COMPONENT_SRC)-usage.c
COMPONENT_ARCHIVE_URL_3=	$(FREEBSD_RAW)/lib/libusbhid/usage.c
COMPONENT_ARCHIVE_HASH_3=	\
	sha256:c9e4bf2eee0f991ddd5e2bbecda50b25055febda9bb8239342b32f87624ce220
COMPONENT_ARCHIVE_4=	$(COMPONENT_SRC)-data.c
COMPONENT_ARCHIVE_URL_4=	$(FREEBSD_RAW)/lib/libusbhid/data.c
COMPONENT_ARCHIVE_HASH_4=	\
	sha256:8f8e2fc1b6f43e1920cbba16e1417bb933e56bafa1f2ec320f96cdd38cf71fb7
COMPONENT_ARCHIVE_5=	$(COMPONENT_SRC)-usbhid.h
COMPONENT_ARCHIVE_URL_5=	$(FREEBSD_RAW)/lib/libusbhid/usbhid.h
COMPONENT_ARCHIVE_HASH_5=	\
	sha256:b6c90049dca075e9cb5708dd31360b30f885cbe82ab3cbceb6963e1b44282ed4
COMPONENT_ARCHIVE_6=	$(COMPONENT_SRC)-usbvar.h
COMPONENT_ARCHIVE_URL_6=	$(FREEBSD_RAW)/lib/libusbhid/usbvar.h
COMPONENT_ARCHIVE_HASH_6=	\
	sha256:bfe5570b6c9a04d0f073a8e1967689b70d89fc0a193665366c3390a0867e94a3
COMPONENT_ARCHIVE_7=	$(COMPONENT_SRC)-usbhid.3
COMPONENT_ARCHIVE_URL_7=	$(FREEBSD_RAW)/lib/libusbhid/usbhid.3
COMPONENT_ARCHIVE_HASH_7=	\
	sha256:50ecbfb55871ec22ba15dae12452422b02bcf28f2f084f0d1202624bba3997c8
COMPONENT_ARCHIVE_8=	$(COMPONENT_SRC)-usb_hid_usages
COMPONENT_ARCHIVE_URL_8=	$(FREEBSD_RAW)/share/misc/usb_hid_usages
COMPONENT_ARCHIVE_HASH_8=	\
	sha256:b06e6c8264251a93c85afb4cfdd3a78141071e60d36cdb9cb6af508d1bffe1e2

# The package's source URL: the library's directory at the tag.
COMPONENT_ARCHIVE_URL=	https://github.com/freebsd/freebsd-src/tree/$(FREEBSD_TAG)/lib/libusbhid

FREEBSD_FILES=	descr.c parse.c usage.c data.c usbhid.h usbvar.h usbhid.3 \
		usb_hid_usages

include $(WS_MAKE_RULES)/common.mk

# Put the downloaded files together as the source tree.
CLEAN_PATHS += $(SOURCE_DIR)
$(SOURCE_DIR)/.unpacked: download $(MAKEFILE_PREREQ)
	$(RM) -r $(SOURCE_DIR)
	$(MKDIR) $(SOURCE_DIR)
	for f in $(FREEBSD_FILES) ; do \
		$(CP) $(USERLAND_ARCHIVES)$(COMPONENT_SRC)-$$f \
		    $(SOURCE_DIR)/$$f || exit 1 ; \
	done
	$(CP) $(COMPONENT_DIR)/files/GNUmakefile $(SOURCE_DIR)/GNUmakefile
	$(CP) $(COMPONENT_DIR)/test/hidparse.c $(SOURCE_DIR)/hidparse.c
	$(TOUCH) $@
unpack:: $(SOURCE_DIR)/.unpacked

COMPONENT_PRE_BUILD_ACTION = ( $(CLONEY) $(SOURCE_DIR) $(@D) )

COMPONENT_BUILD_ARGS +=		CC="$(CC)"
COMPONENT_BUILD_ARGS +=		CPPFLAGS="$(CPPFLAGS)"
COMPONENT_BUILD_ARGS +=		CFLAGS="$(CFLAGS) $(CC_PIC)"
COMPONENT_BUILD_ARGS +=		LDFLAGS="$(LDFLAGS)"
COMPONENT_INSTALL_ARGS +=	$(COMPONENT_BUILD_ARGS)
COMPONENT_INSTALL_ARGS +=	LIBDIR=$(USRLIBDIR.$(BITS))

# FreeBSD has no tests for libusbhid; test/hidparse.c decodes recorded
# joystick reports (with and without a report ID) and checks every value.
COMPONENT_TEST_TARGETS =	check
COMPONENT_TEST_ARGS +=		$(COMPONENT_BUILD_ARGS)
COMPONENT_TEST_TRANSFORMS +=	"-n -e '/^== /p' -e '/^report /p' -e '/ALL OK/p' -e '/FAIL/p'"

# <sys/usb/clients/hid/hid.h> with the hid(4D) HIDIOCGRDESC ioctl
REQUIRED_PACKAGES += system/header/header-usb

# Auto-generated dependencies
REQUIRED_PACKAGES += system/library
