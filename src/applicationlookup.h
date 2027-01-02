// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include "monitor.h"

namespace cutefish::base {
class ApplicationRegistry;
}

// Finds entries among the installed applications. The registry must outlive it.
ApplicationLookup applicationLookup(const cutefish::base::ApplicationRegistry& registry);
