//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLDB_API_SBTIMETRACEPROFILER_H
#define LLDB_API_SBTIMETRACEPROFILER_H

#include "lldb/API/SBDefines.h"
#include "lldb/API/SBError.h"

namespace llvm {
struct TimeTraceProfilerEntry;
} // namespace llvm

namespace lldb {

class SBTimeTraceProfiler;

struct LLDB_API SBTimeTraceProfilerEntry {
private:
  llvm::TimeTraceProfilerEntry *entry;

  SBTimeTraceProfilerEntry(llvm::TimeTraceProfilerEntry *entry);

  friend SBTimeTraceProfiler;
};

class LLDB_API SBTimeTraceScope {
public:
  SBTimeTraceScope(const char *name);
  SBTimeTraceScope(const char *name, const char *detail);

  SBTimeTraceScope(const SBTimeTraceScope &) = delete;
  SBTimeTraceScope(SBTimeTraceScope &&rhs) noexcept;
  SBTimeTraceScope &operator=(const SBTimeTraceScope &) = delete;
  SBTimeTraceScope &operator=(SBTimeTraceScope &&rhs) noexcept;

  ~SBTimeTraceScope();

private:
  llvm::TimeTraceProfilerEntry *entry;
};

class LLDB_API SBTimeTraceProfiler {
public:
  static void Enable(unsigned granularity, const char *proc_name);
  static bool IsEnabled();
  static SBError Finish(const char *out_filename);

  static SBTimeTraceProfilerEntry Begin(const char *name);
  static SBTimeTraceProfilerEntry Begin(const char *name, const char *detail);

  static void End();
  static void End(SBTimeTraceProfilerEntry entry);

private:
  SBTimeTraceProfiler();
};

} // namespace lldb

#endif // LLDB_API_SBTIMETRACEPROFILER_H
