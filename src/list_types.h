/* SPDX-License-Identifier: GPL-2.0 */
/* This linked list implementation is taken from the Linux kernel source code */
#ifndef _LIST_TYPES_H
#define _LIST_TYPES_H

struct list_head {
	struct list_head *next, *prev;
};

#endif /* _LIST_TYPES_H */
