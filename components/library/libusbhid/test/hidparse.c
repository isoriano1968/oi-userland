/*
 * This file and its contents are supplied under the terms of the
 * Common Development and Distribution License ("CDDL"), version 1.0.
 * You may only use this file in accordance with the terms of version
 * 1.0 of the CDDL.
 *
 * A full copy of the text of the CDDL should have accompanied this
 * source.  A copy of the CDDL is also available via the Internet at
 * http://www.illumos.org/license/CDDL.
 */

/*
 * Copyright 2026 isoriano1968
 */

/*
 * hidparse: decode joystick input reports with libusbhid the way the SDL
 * and VICE illumos drivers do (hid_use_report_desc, hid_report_size,
 * hid_start_parse, hid_get_data) and compare with the expected values.
 * Needs no device; checks the parser and the bit extraction on little- and
 * big-endian hosts.  Exit 0 when every value matches.
 */

#include <stdio.h>
#include <usbhid.h>

#define	NELEM(a)	(sizeof (a) / sizeof ((a)[0]))
/* HID 1.11 section 6.2.2.5: bit 0 of a main item, Data (0) / Constant (1) */
#define	MAIN_CONSTANT	0x001

struct expect {
	unsigned char	report[8];
	int		x, y, hat;
	int		buttons;	/* bit n-1 = button n */
};

struct testcase {
	const char		*name;
	const unsigned char	*desc;
	int			desclen;
	int			report_id;	/* expected; NO_REPORT_ID if none */
	int			report_size;	/* expected, bytes with the id */
	const struct expect	*expect;
	int			nexpect;
};

/*
 * A joystick with a report ID: X and Y 8 bit (0..255), a 4 bit hat switch
 * (0..7, 8 = centered), 4 pad bits, 12 buttons, 4 pad bits.
 */
static const unsigned char desc_reportid[] = {
	0x05, 0x01,		/* Usage Page (Generic Desktop) */
	0x09, 0x04,		/* Usage (Joystick) */
	0xa1, 0x01,		/* Collection (Application) */
	0x85, 0x01,		/*   Report ID (1) */
	0x09, 0x30,		/*   Usage (X) */
	0x09, 0x31,		/*   Usage (Y) */
	0x15, 0x00,		/*   Logical Minimum (0) */
	0x26, 0xff, 0x00,	/*   Logical Maximum (255) */
	0x75, 0x08,		/*   Report Size (8) */
	0x95, 0x02,		/*   Report Count (2) */
	0x81, 0x02,		/*   Input (Data,Var,Abs) */
	0x09, 0x39,		/*   Usage (Hat switch) */
	0x15, 0x00,		/*   Logical Minimum (0) */
	0x25, 0x07,		/*   Logical Maximum (7) */
	0x75, 0x04,		/*   Report Size (4) */
	0x95, 0x01,		/*   Report Count (1) */
	0x81, 0x42,		/*   Input (Data,Var,Abs,Null) */
	0x75, 0x04,		/*   Report Size (4) */
	0x95, 0x01,		/*   Report Count (1) */
	0x81, 0x01,		/*   Input (Const) */
	0x05, 0x09,		/*   Usage Page (Button) */
	0x19, 0x01,		/*   Usage Minimum (1) */
	0x29, 0x0c,		/*   Usage Maximum (12) */
	0x15, 0x00,		/*   Logical Minimum (0) */
	0x25, 0x01,		/*   Logical Maximum (1) */
	0x75, 0x01,		/*   Report Size (1) */
	0x95, 0x0c,		/*   Report Count (12) */
	0x81, 0x02,		/*   Input (Data,Var,Abs) */
	0x75, 0x04,		/*   Report Size (4) */
	0x95, 0x01,		/*   Report Count (1) */
	0x81, 0x01,		/*   Input (Const) */
	0xc0			/* End Collection */
};

static const struct expect expect_reportid[] = {
	{ { 1, 0x80, 0x80, 0x08, 0x00, 0x00 }, 128, 128, 8, 0x000 },
	{ { 1, 0x00, 0xff, 0x02, 0x01, 0x00 },   0, 255, 2, 0x001 },
	{ { 1, 0xff, 0x00, 0x07, 0x00, 0x08 }, 255,   0, 7, 0x800 },
	{ { 1, 0x12, 0x34, 0x04, 0xa5, 0x05 },  18,  52, 4, 0x5a5 },
};

/*
 * The descriptor of the DragonRise "Generic USB Joystick" family (USB
 * vendor 0x0079), which the cheap USB joysticks and arcade sticks use: no
 * report ID, five 8 bit axes (X, Y, Z, Z, Rz), a 4 bit hat switch with a
 * null state, 12 buttons, 8 vendor bits; plus an output report.  The input
 * report is 8 bytes.
 */
static const unsigned char desc_dragonrise[] = {
	0x05, 0x01, 0x09, 0x04, 0xa1, 0x01, 0xa1, 0x02,
	0x75, 0x08, 0x95, 0x05, 0x15, 0x00, 0x26, 0xff,
	0x00, 0x35, 0x00, 0x46, 0xff, 0x00, 0x09, 0x30,
	0x09, 0x31, 0x09, 0x32, 0x09, 0x32, 0x09, 0x35,
	0x81, 0x02, 0x75, 0x04, 0x95, 0x01, 0x25, 0x07,
	0x46, 0x3b, 0x01, 0x65, 0x14, 0x09, 0x39, 0x81,
	0x42, 0x65, 0x00, 0x75, 0x01, 0x95, 0x0c, 0x25,
	0x01, 0x45, 0x01, 0x05, 0x09, 0x19, 0x01, 0x29,
	0x0c, 0x81, 0x02, 0x06, 0x00, 0xff, 0x75, 0x01,
	0x95, 0x08, 0x25, 0x01, 0x45, 0x01, 0x09, 0x01,
	0x81, 0x02, 0xc0, 0xa1, 0x02, 0x75, 0x08, 0x95,
	0x04, 0x46, 0xff, 0x00, 0x26, 0xff, 0x00, 0x09,
	0x02, 0x91, 0x02, 0xc0, 0xc0
};

/*
 * Byte 5: hat in bits 0-3, buttons 1-4 in bits 4-7; byte 6: buttons 5-12;
 * byte 7: vendor bits (ignored).  Hat 15 is outside 0..7: centered.
 */
static const struct expect expect_dragonrise[] = {
	{ { 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x0f, 0x00, 0x00 }, 127, 127, 15,
	    0x000 },
	{ { 0x00, 0xff, 0x80, 0x80, 0x80, 0x1f, 0x00, 0x40 },   0, 255, 15,
	    0x001 },
	{ { 0xff, 0x00, 0x80, 0x80, 0x80, 0x22, 0x08, 0x00 }, 255,   0,  2,
	    0x082 },
	{ { 0x7f, 0x00, 0x80, 0x80, 0x80, 0xf6, 0xff, 0xff },
	    127,   0,  6, 0xfff },
};

static const struct testcase tests[] = {
	{ "joystick with report id", desc_reportid, sizeof (desc_reportid),
	    1, 6, expect_reportid, NELEM(expect_reportid) },
	{ "dragonrise generic joystick", desc_dragonrise,
	    sizeof (desc_dragonrise), NO_REPORT_ID, 8, expect_dragonrise,
	    NELEM(expect_dragonrise) },
};

static int
run(const struct testcase *tc)
{
	report_desc_t rd;
	hid_data_t d;
	hid_item_t h;
	int size, fails = 0, rid = NO_REPORT_ID, t;

	printf("== %s (%d bytes)\n", tc->name, tc->desclen);
	rd = hid_use_report_desc((unsigned char *)tc->desc, tc->desclen);
	if (rd == NULL) {
		printf("FAIL: hid_use_report_desc\n");
		return (1);
	}
	/* the report ID of the first input item, as the drivers find it */
	d = hid_start_parse(rd, 1 << hid_input, -1);
	while (hid_get_item(d, &h) > 0) {
		if (h.kind == hid_input) {
			rid = h.report_ID;
			break;
		}
	}
	hid_end_parse(d);
	size = hid_report_size(rd, hid_input, rid);
	printf("report id %d, input report size %d: %s\n", rid, size,
	    (rid == tc->report_id && size == tc->report_size) ? "ok" : "FAIL");
	if (rid != tc->report_id || size != tc->report_size)
		fails++;

	for (t = 0; t < tc->nexpect; t++) {
		const struct expect *e = &tc->expect[t];
		int x = -1, y = -1, hat = -1, buttons = 0;

		d = hid_start_parse(rd, 1 << hid_input, rid);
		while (hid_get_item(d, &h) > 0) {
			int v;

			if (h.kind != hid_input || (h.flags & MAIN_CONSTANT))
				continue;
			v = hid_get_data(e->report, &h);
			if (HID_PAGE(h.usage) == 0x01) {
				switch (HID_USAGE(h.usage)) {
				case 0x30: x = v; break;
				case 0x31: y = v; break;
				case 0x39: hat = v; break;
				}
			} else if (HID_PAGE(h.usage) == 0x09 && v) {
				buttons |= 1 << (HID_USAGE(h.usage) - 1);
			}
		}
		hid_end_parse(d);
		printf("report %d: x %d y %d hat %d buttons 0x%03x %s\n", t,
		    x, y, hat, buttons,
		    (x == e->x && y == e->y && hat == e->hat &&
		    buttons == e->buttons) ? "ok" : "FAIL");
		if (x != e->x || y != e->y || hat != e->hat ||
		    buttons != e->buttons)
			fails++;
	}
	hid_dispose_report_desc(rd);
	return (fails);
}

int
main(void)
{
	unsigned int i;
	int fails = 0;

	for (i = 0; i < NELEM(tests); i++)
		fails += run(&tests[i]);
	printf("%s\n", fails ? "FAILED" : "ALL OK");
	return (fails != 0);
}
