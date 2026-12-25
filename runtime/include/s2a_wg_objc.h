// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 S2Arm contributors
// 帧间隔工作组系统调用外壳的 C 接口（定义在 ios/wg_objc.m，只在 Apple 壳里链）。
//   AudioWorkIntervalCreate 与 os_workgroup_* 都是会抛 ObjC 异常的系统接口；纯 C 的 thread.c 裸调时异常会穿过 C 栈直接
//   std::terminate → SIGABRT（D-5EAP：iPhone18,1 / iOS 27.3 上 AudioWorkIntervalCreate 抛 NSInternalInconsistencyException
//   「Failed to create work interval」，玩到第 4 局途中整进程崩）。外壳把每个调用用 @try/@catch 包住，捕异常记一行中文日志并降级。
//   thread.c 弱引用这组符号：iOS 壳（IOS_SRCS 收 ios/*.m）有定义；Mac 原生宿主 / 原生单测不链 ios/*.m，符号为空，wg_on() 判空降级。
#pragma once
#include <os/workgroup.h>
#include <stdint.h>

// AudioWorkIntervalCreate 建帧间隔工作组；抛异常 / 找不到 / 返回空都记红日志后返回 NULL（thread.c 据此关功能）。
os_workgroup_interval_t s2a_wg_make(const char *name) __attribute__((weak_import));
// os_workgroup_join：返回系统 errno 风格码（0 成功）；抛异常时记红日志返回非 0（INT_MIN），调用方按加入失败处理。
int  s2a_wg_join(os_workgroup_t wg, os_workgroup_join_token_t tok) __attribute__((weak_import));
// os_workgroup_leave：抛异常记红日志、吞掉（离开失败无可补救，别再二次抛穿 C 栈）。
void s2a_wg_leave(os_workgroup_t wg, os_workgroup_join_token_t tok) __attribute__((weak_import));
// os_workgroup_interval_start / finish：返回系统码（0 成功）；抛异常记红日志返回非 0（INT_MIN）。
int  s2a_wg_interval_start(os_workgroup_interval_t wg, uint64_t start, uint64_t deadline) __attribute__((weak_import));
int  s2a_wg_interval_finish(os_workgroup_interval_t wg) __attribute__((weak_import));
