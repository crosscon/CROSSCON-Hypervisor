## SPDX-License-Identifier: Apache-2.0
## Copyright (c) Bao Project and Contributors. All rights reserved.

platform-cppflags += -DPLAT_TIMER_USE_CTIMER0=1
platform-cppflags += -DSDTZM_HVC_PRIORITY=1

CONTEXT_SWITCH_COUNTER ?= DWT
ifneq ($(filter $(CONTEXT_SWITCH_COUNTER),DWT TIMER),$(CONTEXT_SWITCH_COUNTER))
$(error CONTEXT_SWITCH_COUNTER must be DWT or TIMER)
endif
ifeq ($(CONTEXT_SWITCH_COUNTER),TIMER)
platform-cppflags += -DCONTEXT_SWITCH_USE_TIMER
endif
