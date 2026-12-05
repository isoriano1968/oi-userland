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

BUILD_STYLE=		archive
include ../../../make-rules/shared-macros.mk

COMPONENT_NAME=		0ad-data
COMPONENT_VERSION=	0.28.0
COMPONENT_SUMMARY=	0 A.D. - game data (art, audio, maps, scripts)
COMPONENT_PROJECT_URL=	https://play0ad.com/
COMPONENT_SRC=		0ad-$(COMPONENT_VERSION)
COMPONENT_ARCHIVE=	$(COMPONENT_SRC)-unix-data.tar.xz
COMPONENT_ARCHIVE_HASH=	\
	sha256:e844b30ae2102c47e0a4fff2f0e0ef05ba0cebb1890aa72276fa12457c39526f
COMPONENT_ARCHIVE_URL=	https://releases.wildfiregames.com/$(COMPONENT_ARCHIVE)
COMPONENT_FMRI=		games/0ad-data
COMPONENT_CLASSIFICATION=	Applications/Games
COMPONENT_LICENSE=	GPL-2.0-or-later AND CC-BY-SA-3.0 AND \
	(GPL-3.0-or-later WITH Font-exception-2.0) AND OFL-1.1 AND \
	Bitstream-Vera AND BSD-3-Clause AND MIT AND ODbL-1.0
COMPONENT_LICENSE_FILE=	0ad-data.license

# The data is only used by games/0ad, which is built for x86 only.
BUILD_ARCH=		i386

include $(WS_MAKE_RULES)/common.mk

ZEROAD_DATADIR=		$(PROTOUSRSHAREDIR)/0ad

build:

install: prep
	$(MKDIR) $(ZEROAD_DATADIR)
	$(CP) -R $(SOURCE_DIR)/binaries/data/config \
		$(SOURCE_DIR)/binaries/data/mods \
		$(SOURCE_DIR)/binaries/data/tools $(ZEROAD_DATADIR)/

test:	$(NO_TESTS)

# The license texts are inside the mod archives, next to the files they
# cover; the two shaders from NVIDIA and AMD carry theirs in a header.
UNZIP=			/usr/bin/unzip
ZEROAD_MODS=		$(SOURCE_DIR)/binaries/data/mods
ZEROAD_MOD_LICENSES= \
	mod:art/LICENSE.txt mod:audio/LICENSE.txt \
	public:art/LICENSE.txt public:audio/LICENSE.txt \
	public:maps/random/LICENSE.txt \
	mod:fonts/LICENSE.txt mod:fonts/DejaVu-LICENSE.txt \
	mod:fonts/FreeFont-LICENSE.txt mod:fonts/LibBiolinum-LICENSE.txt \
	mod:fonts/source-han-sans?-LICENSE.txt
ZEROAD_MOD_HEADERS= \
	mod:shaders/glsl/fxaa.fs mod:shaders/glsl/cas.fs

license-separator = \
	t="--- $(1) " ; \
	printf '%s%s\n\n' "$$t" "$$(printf '%*s' $$((75 - $${\#t})) '' | $(TR) ' ' '-')" ;

update-license-file: prep
	( \
		for e in $(ZEROAD_MOD_LICENSES) ; do \
			m=$${e%%:*} ; f=$${e#*:} ; \
			$(call license-separator,mods/$$m/$$f) \
			$(UNZIP) -p $(ZEROAD_MODS)/$$m/$$m.zip "$$f" | \
				$(GSED) -e '$$a\' ; printf '\n' ; \
		done ; \
		for e in $(ZEROAD_MOD_HEADERS) ; do \
			m=$${e%%:*} ; f=$${e#*:} ; \
			$(call license-separator,mods/$$m/$$f) \
			$(UNZIP) -p $(ZEROAD_MODS)/$$m/$$m.zip "$$f" | \
				$(GSED) -n -e '/Copyright/,/SUCH DAMAGE\|DEALINGS IN THE SOFTWARE/s,^// \?,,p' ; \
			printf '\n' ; \
		done ; \
	) | $(TR) -d '\r' > $(COMPONENT_DIR)/$(COMPONENT_LICENSE_FILE)

# Auto-generated dependencies
