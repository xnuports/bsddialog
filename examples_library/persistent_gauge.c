/*-
 * SPDX-License-Identifier: CC0-1.0
 *
 * Written in 2026 by Devin Teske.
 * To the extent possible under law, the author has dedicated all copyright
 * and related and neighboring rights to this software to the public domain
 * worldwide. This software is distributed without any warranty, see:
 *   <http://creativecommons.org/publicdomain/zero/1.0/>.
 */

/*
 * Exercise the persistent gauge API the way an embedder that owns the
 * update loop does: keep_tite, noflush theme, fill backdrop, then
 * open/update/flush/close. Capture the tty byte stream (e.g. via
 * script(1)) and assert no clear_screen (CSI-H / CSI-2J) on each tick.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <bsddialog.h>
#include <bsddialog_theme.h>

int
main(void)
{
	struct bsddialog_conf conf;
	unsigned int i;
	char text[64];

	if (bsddialog_init_notheme() == BSDDIALOG_ERROR) {
		fprintf(stderr, "%s\n", bsddialog_geterror());
		return (1);
	}

	/* Caller owns TITE / backdrop / theme install. */
	bsddialog_keep_tite();
	if (bsddialog_set_default_theme_noflush(BSDDIALOG_THEME_FLAT) !=
	    BSDDIALOG_OK) {
		fprintf(stderr, "%s\n", bsddialog_geterror());
		bsddialog_end();
		return (1);
	}
	bsddialog_fill_backdrop();

	bsddialog_initconf(&conf);
	conf.title = "persistent-gauge";

	if (bsddialog_gauge_open(&conf, "starting", 8, 40, 0) !=
	    BSDDIALOG_OK) {
		fprintf(stderr, "%s\n", bsddialog_geterror());
		bsddialog_end();
		return (1);
	}
	bsddialog_gauge_flush();

	for (i = 0; i <= 100; i += 10) {
		snprintf(text, sizeof(text), "progress %u%%", i);
		if (bsddialog_gauge_update(text, 8, 40, i) != BSDDIALOG_OK) {
			fprintf(stderr, "%s\n", bsddialog_geterror());
			bsddialog_gauge_close();
			bsddialog_end();
			return (1);
		}
		bsddialog_gauge_flush();
		usleep(50 * 1000);
	}

	bsddialog_gauge_close();
	bsddialog_end();
	return (0);
}
