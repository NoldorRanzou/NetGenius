/*
 * NetKeenSkins.h
 *
 * Paso K4-66a: the 11 extra characters of NetKeen (by Lemm and Ceilick) for Keen Galaxy.
 * Include it only from CEGAGraphicsGalaxy.cpp (it is big).
 * Pixels are packed: a colour ('.' = transparent, 0-F = EGA colour) and how many times it repeats (a = 1, b = 2...).
 */
#ifndef NETKEENSKINS_H_
#define NETKEENSKINS_H_

#include "NetKeenGfx.h"
#include <vector>

const int NK_SKINS = 12;       // 0 = the normal Keen, 1-11 = the pictures below (Paso K4-75d: 8-11 are new)
const int NK_SKIN_POSES = 85;  // 65 normal poses + 20 throwing poses

struct NetKeenSkinPic
{
    int w, h, offX, offY;
    const char *pix;
};

// Which Keen 4 sprite each normal pose replaces: { pose, sprite }
// Paso SKN3: looking down (sprites 36 and 37) is pose 19, crouching, all the time: NetKeen does the same.
// Pose 20 is not looking down: NetKeen uses it for another action, so here nobody uses it
static const int gNetKeenPoseMap[][2] =
{
    { 0, 6 }, { 1, 7 }, { 2, 8 }, { 3, 9 }, { 4, 10 }, { 5, 11 }, { 6, 12 }, { 7, 13 }, { 8, 14 }, { 9, 15 },
    { 10, 16 }, { 11, 17 }, { 12, 18 }, { 13, 19 }, { 14, 20 }, { 15, 21 }, { 16, 22 }, { 17, 23 }, { 17, 25 },
    { 17, 26 }, { 17, 27 }, { 17, 28 }, { 17, 29 }, { 17, 30 }, { 17, 31 }, { 17, 32 }, { 17, 33 }, { 17, 34 },
    { 17, 35 }, { 18, 24 }, { 19, 36 }, { 19, 37 }, { 21, 38 }, { 22, 39 }, { 23, 43 }, { 24, 44 }, { 25, 45 },
    { 26, 46 }, { 27, 47 }, { 28, 48 }, { 29, 49 }, { 30, 56 }, { 31, 57 }, { 32, 58 }, { 33, 59 }, { 34, 60 },
    { 35, 61 }, { 36, 62 }, { 37, 63 }, { 38, 64 }, { 39, 65 }, { 40, 66 }, { 41, 67 }, { 42, 68 }, { 43, 69 },
    { 44, 70 }, { 45, 71 }, { 46, 72 }, { 47, 73 }, { 48, 74 }, { 49, 75 }, { 50, 76 }, { 51, 77 }, { 52, 78 },
    { 53, 79 }, { 54, 80 }, { 55, 81 }, { 56, 82 }, { 57, 83 }, { 58, 84 }, { 59, 85 }, { 60, 86 }, { 61, 87 },
    { 62, 88 }, { 63, 89 }, { 64, 90 },
};

static const NetKeenSkinPic gNetKeenSkinPics[(NK_SKINS-1)*NK_SKIN_POSES] =
{
    // ---- skin 1: Lindsey ----
    { 24, 32, 0, 0,
      ".m0a.t0a.a0aEa0a.q0bEa0aEa4aEa0a.o0a6bEf0a.n0j.n0a8a0b8a6c0b.n0c8a0a6b0a6a0b.l0a8a0b8a6b8a6b0b.l0a8a0b8a6e0b.l0d8a6a8b6b0b.k0a8a0d6c8a0c.k0f8c0a3a0a.l"
      "0a3b0d3aBb0a3a0a.j0a3bBa3aBa0bBd3a0a.j0a3aBd0aBe0a.k0bBc3bBe0a.l0b8a6a0a3aBc3a0b.m0a8a6a0a3e0c.l0a8a6a0a8a3cEa0a6a0a.l0a8a6b0bEbBa0a6a0a.m0a8a6c0aBb0b"
      ".o0a8a6b0aBb0a.p0dBa0aBa0b.o0a3aBc0aBb0a.o0a3aBc0aBb0a.o0a3aBc0aBc0a.m0a3bBc0a3aBa0aEa0a.k0a3bBd0b7aEb0a.k0a3bBd0aEa0aEb0a.k0a3d6a7aEb0aEa0a.m0a8a6bEd"
      "0b.n0aEf0a.i" },
    { 24, 30, 0, 1,
      ".z.q0a.u0bEa0a.p0dEa0aEa0a.o0a6cEd0a.o0j.m0g8a6a0a.n0a8a0d8a6a0b.m0a8a0e8a6c0a.l0a8a0e8a6b0a.l0a8a0d8a0a8a6b0a.k0a8a0c8a0a8a0b8a0a.l0b3aBb0a8a0aBa3a0b"
      ".l0a3aBd0bBb3a0a.l0aBe3a0aBc0a.m0a3aBb0a3aBc0b.m0a8a6b0a3bBb0a6a0a.l0a8a6b0b3b0a6b0a.m0a8a6b0d8a6a0a.m0b8a6d0c.m0a3a0c8b6a0aBa0a.m0b3c0cBb0a.l0aEb3bBe"
      "0a.m0aEa6a3bBd0a.n0aEa6b3bBa0b.m0cEb7a0c.n0aEb0aEc0a.p0aEa6b0aEc0a.o0aEc7a0c.q0aEe0a.k" },
    { 24, 30, 0, 2,
      ".r0a.t0a.a0aEa0a.q0bEa0aEa4a0a.o8a6bEe0a.n0k.l0a8a0e8a6b0a.k0b8a0e8a6a0a6a0a.j0a8b0f8a6d0a.h0a8a0d8a0c8a6c0a.i0f8a0c8a6a8a0a.l0a3c0a8a0a8a0a8a0a.l0a3a"
      "Bc0d3a0a.m0a3aBd3a0a8aBb0c.j0a8a6aBb3a0b8aBb8a6b0a.i0a8a6a0c3aBd8a6b0a.i0a8a6a0a3bBd0a8b6a0a.i0a8b0a3aBd3a0a6a0b.j0a8a6bEa3aBc0c.l0a8a6b0aEd0a.m0eBd0a"
      ".l0b3b0a3bBd0a.k0aEb3c0a3bBd0a.j0aEb6a3c0b3aBd0a.i0aEb6a0a3b0a.a0a3aBc0a.i0aEc7a0b.a0a3bBd0a.i0aEc0a.b0a3bBd0b.i0aEc0a.b0a3bBb3a0aEa0a.i0c.b0aEa6c7aEc"
      "0a.n0aEh0a.o0aEf0a.e" },
    { 24, 32, 0, 0,
      ".o0a.u0bEa0a.p0dEa0aEa0a.o0a6dEc0b.m0k.m0a8a0e8a6a0a.m0a8a0e8a6a0b.m0a8a0e8a6c0a.k0a8a0d8a0a8a6b0a.k0a8a0c8a0a8a0a8a6a8a0a.k0j8a0a.m0a3aBb3a0c3a0a3a0a"
      ".k0a3aBd3a0bBa3a0b.k0a3aBe0aBc0a.m0a3aBb0a3a0aBc0a.m0a8a6a0b3aBd0a.m0a8a6a0b3aBb3aBa0a.m0a8a6b3e0a.o0a8a6aEa3c0b.o0a8a6a0cEa0c.n0c8a6b0aBa0b.n0a3a0a8a"
      "6b0aBa0c.n0e3b0c.m0b3aBc3a0a3a0a.m0a3cBc0c.m0a3bBc3a0bEa0a.l0b3aBd0aEc0a.k0aEb3aBd0aEb0a.l0aEa6a0a3aBb0d.m0aEb6a0cEa0a.p0aEb7aEc0a.q0aEd0a.n" },
    { 24, 29, 0, 2,
      ".q0b.u0a6a0a.p0f6aEa0a.n0a6eEc0a.n0j.m0a8a0f8a6a0a.m0a8a0f8a6a0a.l0b8a0c8a0b8a6a0a.l0a8a0d8a0c8a0a.k0b8a0c8a0e.k0a3aBa0d8a0a8a0b.b0b.g0b3b8a0b8a0a3aBa"
      "0a8a0b6b0a.e0a8c3a8a0b8a3aBc0b6c0a.e0a8a6a0d3a0a3bBb0a6b0a8a0a.e0b8a6a0a3a0a3a0a3b6d8a0b.g0d3d0b8d0a.l0a3eBa0d.m0a6b3d0a.p0a3a6cEa0a.q0a3cBb0a.n0e3bBb"
      "0a.m0aEa3eBb0aBa0a.k0aEa6a3aBe0a3aBb0a.j0aEa6a3cBb0a3bBc0a.i0aEb7a0e3bBc0a.a0a.g0aEe0a.a0a3bBc0bEa0a.g0aEc0a.c0a3bBa3aEc0a.h0c.c0aEa6c7aEc0a.n0aEg0a.d" },
    { 24, 32, 0, 0,
      ".l0a.t0a.a0aEa0a.p0cEa0aEa4aEa0a.n0a6dEd0a.n0k.l0a8a0e8a6b0a.k0b8a0e8a6a0a6a0a.j0a8b0f8a6d0a.h0a8a0d8a0c8a6c0g.c0f8a0c8a6b0a3aBa6e0a.c0b3c0a8a0a8a0a8a"
      "0a3aBb8b6a8a6b0a.b0a3aBc0c6b0b3bBa0e6a0a.b0a3aBc3aBf0a3a0a.e0a.d0a3aBb0a3aBf0a.j0a8a0a3a0a3bBf0a.i0a8a6b0a.a0a3aBd3a0a.j0a8a6a0a.b0a3f0a.j0a8a6b0b.a0a"
      "3bEd0a.j0c6b0a6aEbBe0a.i0a8a6a8b0a3aBc3bBc0a.h0a6b0c3aBc0a3bBb0a.i0b.a0a3aBc0a.a0a3aBc0a.j0a3aBd0a.a0a3aBc0a.i0a3bBc0a.a0a3bBc0a.h0a3bBd0a.a0a3bBc0a.g"
      "0aEa3bBc3a0bEa0a3bBa3a0a.g0aEa0a3bBa3a0a.a0aEa6b7a0b.h0aEb6a0c.b0aEe0a.h0aEc7aEa0a.c0aEe0a.h0aEd0a.d0aEc0a.j0aEb0a.f0c.l0b.r" },
    { 24, 31, 0, 0,
      ".l0a.t0a.a0aEa0a.q0bEa0aEa4aEa0a.o0a6bEf0a.n0j.m0b8a0b6d0c.l0a8a0b8a0a6b0a6a0b.l0a8a0b8a6b8a6b0b.l0a8a0b8a6e0b.k0b8a0b8a6a8b6b0b.j0a3b0a8a0b6d0aBb0b.f"
      "0b3bBb0c3cBa0a3a8a6b0a.d0a8a0b3aBc0aBf0a8a6c0a.c0a6d0a3a0a3bBe0d6b0a.b0a6a8b0a.a0b3bBe0a.c0a6a0a.b0a6a0b.c0a3bBe0a.d0a.d0a.f0a3eBa0a.p0aEf0a.o0a3bBe3a"
      "0a.m0a3bBc3aBc0a.i0d3bBc0a3bBc0a.g0aEa3dBc0a.a0a3bBb0a.f0aEa0a3aBe0a.b0a3bBb0a.f0aEa0a3aBd0a.b0a3bBc0a.f0aEa6a3bBb0a.c0a3aBd0a.f0aEb7a0a3b0a.b0aEa0a3a"
      "Bb3a0a.g0aEd0a.c0aEa6a0b3a0a.i0aEb0a.d0aEb7aEa0a.k0b.e0aEd0a.s0aEd0a.s0d.h" },
    { 24, 31, 0, 0,
      ".z.j0a.b0a.s0aEa0bEa0a.p0a6bEc4aEa0a.n0a8a0c8aEd0a.l0a8a0j.l0a8a0b8a0b8a6b0a.m0c8a0b8a0a6a0b.l0b8a0a8a0b6c8a0b.g0d3c0a8a0a8a6c0c.f0a6c0a6aBc0b8a6a8a0a"
      "3b0a.f0a6b8a0b3aBa0a8a0a3a8b3bBb0a.f0c.b0b3a0bBc3aBc0a.l0cBe0aBa8b0a.k0a3bBe0b6b8a0a.k0a3bBc3a0a.a0a8a6b0a.j0aEb3c0a.b0a6a8a6a8a0a.g0b3aBbEc0a.c0c8a0a"
      ".d0c3bBg0a.e0a.d0a3cBe3aBd0a.i0a3aBe3a0b3bBc0a.g0aEa0a3aBc0b.b0a3aBd0a.f0aEa6a0a3c0a.c0a3bBd0a.e0aEb7aEa0b.d0a3bBd0a.e0aEd0a.f0a3bBb3a0a.e0aEc0a.g0aEa"
      "0a3b0a.g0aEa0a.h0aEa6b0aEa0a.g0a.i0aEb7aEb0a.r0aEe0a.r0bEb0a.u0b.d" },
    { 24, 32, 0, 0,
      ".j0a.v0aEa0a.a0a.r0aEa4aEa0aEa0b.o0a6aEg0a.n0j.n0b8a6c0a8a0b.n0a8a0a6b0a6a0d.l0b8a6a8a6c0a8a0b.l0b8a6e0a8a0b.l0b8a6a8b6b0a8a0b.l0c8a6c0a8a0d.k0b3a0a8c"
      "0f.k0a3a0a3aBb0a8a0b3aBa0b.j0a3bBd0a3bBc0a.j0b3aBd0a3aBd0a.k0a3aBd3cBb0a.m0a3aBb3b0a8a6a0a.m0b3e0a8a6a0a.m0bEa3c0b6b0a.l0a8a0a3aEb0b8a6b0a.l0a8a0a3b0a"
      "8a6c0a.n0b3a0b8a6b0a.p0a3a0a3a0d.o0a3b0a3aBc0a.o0a3b0a3aBc0a.n0a3c0a3aBc0a.m0aEa0a3b0a3aBd0a.l0aEb7a0b3bBd0a.k0aEb0aEa0a3bBc3a0a.l0aEa0aEb7a6a3c0a.n0b"
      "Ed6bEa0a.p0aEf0a.g" },
    { 24, 30, 0, 1,
      ".z.b0a.v0a6a0b.t0a6a0a6a0d.p0a6dEc0a.n0j.o0a8a6a0g.n0b6b8a0e.m0a8a6c0g.m0a6c0a8a0e.m0a8a6b0a8a0b8a0c.m0a8a6a0a8a0a8a0e.l0cBa0cBb3a0b.l0a3bBa0bBe0a.l0a"
      "3aBb0a3bBd0a.l0bBc3a0a3aBb0a.l0a6a0a3aBb3a0a6b8a0a.l0a6b0a3b0b6b8a0a.l0a6a8a0d6b8a0a.n0c6d8a0b.n0a3a0a6a8b0cBa0a.m0a3b0c3aBb0b.n0a3bBeEb0a.n0a3bBc3a6a"
      "Ea0a.o0b3c6bEa0a.q0c7aEb0c.q0aEc0aEb0a.o0aEc0a6bEa0a.p0c7aEc0a.p0aEe0a.f" },
    { 24, 30, 0, 2,
      ".e0a.v0a6a0a.a0a.s0a4a6a0a6a0c.p0a6dEd.o0j.n0a8a6b0a8a0d.n0a8a0a6b0a8a0d.l0a8b6c0h.k0a8a6c0a8a0g.k0a8a6b0a8a0a8a0f.k0a8a0d8a0f.l0b8a0a8a0a3aBb0a.n0a3a"
      "0dBd0a.j0c3aBa8a0a3bBc3a0a.i0a6b8a3aBa8a0b3c6a8a0a.i0a6b8a3aBc3a0c6a8a0a.i0a6a8b0a3aBe0a6a8a0a.j0b6a0a3bBd0a8b0a.l0c3bBa3aEa6b8a0a.n0aEd0a6b8a0b.n0a3a"
      "Bc0cBb0b.k0a3aBd3a0a3aBbEb0a.i0a3aBc3a0c3aBa6aEb0a.i0a3aBc0a.a0a3b0a6aEb0a.h0a3bBd0a.a0b7aEc0a.g0b3aBd3a0a.b0aEc0a.g0aEa0a3bBb3a0a.b0aEc0a.h0aEc7a6cEa"
      "0a.b0c.i0aEh0a.o0aEf0a.k" },
    { 24, 32, 0, 0,
      ".h0a.c0a.r0a6a0f.p0a6a0a6a0e.o0a6cEd0b.n0j.n0a8a6a0a8a0e.n0b6b0g.l0a8a6c0a8a0e.m0a6c0a8a0f.l0a8a6b0a8a0a8a0e.l0a8a0j.k0a3a0a3a0a8a0a3aBc0a.l0b3b0b3bBd"
      "0a.l0a3aBb0a3bBd0a.l0a3aBb0a3a0a3aBa3a0a.m0a3aBc3a0b6a8a0a.m0a3bBb3a0b6a8a0a.n0a3e6b8a0a.o0a3cEa6a8a0a.p0aEa0c6a8a0a.o0a3a0a6b8a0c.o0a3a0a6b8a0aBa0a.n"
      "0b3b0e.o0a3a0a3aBc3a0b.n0d3aBe0a.n0aEa0b3aBd3a0a.m0aEc0a3aBd0b.m0aEb0a3bBb3aEb0a.m0d3c0a6aEa0a.o0aEa0c6aEb0a.o0aEc7aEb0a.q0aEd0a.d" },
    { 24, 29, 0, 2,
      ".f0a.v0aEa0a.t0a6aEa0f.o0a6cEe0a.m0k.n0a8a6a0f8a0a.m0a8a6a0f8a0a.m0a8a6a0b8a0c8a0b.l0a8a0c8a0d8a0a.m0e8a0c8a0b.i0b.b0b8a0a8a0d3aBa0a.g0a6b0b8a0a3b0a8a"
      "0b8aBb0b.f0a6c0b3aBc8a0b8a3a8c0a.e0a8a0a6b0a3aBc0a3a0d6a8a0a.f0b8a6dBa3a0aBa0aBa0a6a8a0b.h0a8d0b3aBc0d.j0d3cBc.q0a3bBbEb.r0a6aEcBa.r0a3bBc.q0b3bBb0c.n"
      "0b3a0a3bBeEa.k0b3c0a3bBc3a6aEa.j0a3bBc0a3e6aEa0a.g0a.a0a3aBd0e7aEb0a.f0aEa0b3aBc3a0a.a0aEe0a.f0aEc3d0a.b0bEc0b.f0aEc7a6cEa0a.b0e.h0aEg0a.c0c.e" },
    { 24, 32, 0, 0,
      ".k0a.v0aEa0a.a0a.r0a6a4aEa0aEa0c.o0a6bEf0a.m0k.n0a8a6b0a8a0e.m0a8a0a6b0h.j0a8b6c0a8a0g.d0g8a6c0a8a0a8a0f.b0a6e3b0a8a6b0c8a0f.a0a6a8a6a8c3aBb0a8a0a8a0a"
      "8a0a3aBb0b.b0a6a0e3aBa3a0b6b0cBd0a.c0a.e0a3a0a3cBc3bBc0a.j0a3bBe0a3c0a.k0a3bBe3a0a3a0a6a0a.k0a3aBd3a0a.a0a8a6b0a.j0a3dBa3a0a.b0a8a6a0a.i0aEd3b0a.a0b8b"
      "6a0a.h0a3aBdEb6a0a8b0c.h0a3aBc3bBb3a0a8a6c0a.h0a3aBb3a0a3bBb0c8a6a0a.g0a3aBb3a0a.a0a3aBc0a.a0b.h0a3aBc0a.a0a3aBd0a.j0a3aBd0a.a0a3aBd0a.i0a3bBb3a0a.a0a"
      "3bBd0a.h0a3d0aEa0b3bBc3aEa0a.h0b7a6bEa0a.a0a3d0aEa0a.h0aEe0a.b0c6aEb0a.g0aEe0a.c0aEa7aEc0a.h0aEc0a.d0aEd0a.j0c.f0aEb0a.u0b.d" },
    { 24, 31, 0, 0,
      ".k0a.v0aEa0a.a0a.r0aEa4aEa0aEa0b.o0a6aEg0a.n0j.n0b8a6c0a8a0b.m0b8a0a6b0a6a0d.l0b8a6a8a6c0a8a0b.l0b8a6e0a8a0b.l0c6a8b6b0e.i0b3aBa8a0a6c0a8a0bBb0a.g0a6b"
      "8a3a0a3d0c3aBc0b.d0a6c8a0a3bBd0a3bBa3a0b8a0a.b0a6b0d3bBd3a0a3a0a6d0a.b0a6a0a.c0a3aBe3a0b.a0a8b6a0a.c0a.d0a3aBd3b0a.c0b6a0a.h0a3f0a.f0a.i0aEf0a.o0a3bBe"
      "3a0a.n0a3aBb3cBc0a.l0a3bBb3a0a3bBc0d.h0a3aBb3a0a.a0a3bBeEa0a.g0a3aBb3a0a.b0a3bBd0aEa0a.f0a3aBc3a0a.b0a3bBb3a0aEa0a.f0a3bBb3a0a.c0a3d6aEa0a.f0a3d0aEa0a"
      ".b0a3b0a7aEb0a.g0a3a0b6aEa0a.c0aEd0a.i0aEa7aEb0a.d0aEb0a.j0aEd0a.e0b.j0aEd0a.s0d.l" },
    { 24, 31, 0, 0,
      ".z.f0a.b0a.s0aEa0bEa0b.p0aEa4aEe0a.n0a6bEb8a0c8a0a.m0j8a0a.m0a6c0b8a0b8a0a.m0b6a0a6a0b8a0c.m0a8a6c0b8a0a8a0b.l0b6d0a8a0a3aBb0d.g0a3aBa0a8a6a8a0b3bBa6a"
      "0a6c0a.e0a3aBb3a8b3a0a8a0a3b0b8a6b0a.e0a3aBb3aBc0b3a0b.b0c.e0a8b3a0a3aBd0c.j0a8a6b0b3aBd3b0a.i0a6b8a0a.a0a3bBb3b0a.i0a8a6a8a6a0a.b0a3cEb0a.i0a8a0c.c0a"
      "6aEbBb3a0b.h0a.e0a3aBg3a0c.j0a3aBc3bBg0a.h0a3bBb3a0b3bBe0a.g0a3bBc0a.b0a3cBa3a0aEa0a.e0a3bBc3a0a.c0a3c0a6aEa0a.e0a3bBc3a0a.d0bEa7aEb0a.e0a3bBb3a0a.f0a"
      "Ed0a.f0a3b0aEa0a.g0aEc0a.e0aEa0a6bEa0a.h0aEa0a.f0aEb7aEb0a.i0a.f0aEe0a.r0aEb0b.t0b.r" },
    { 24, 32, 0, 2,
      ".k0a.t0a.a0aEa0a.a0a.p0aEa0aEa4aEa0aEa0a.n0a6aEh0a.m0k.m0c8a0a6b0a8a0b.m0a8a0a6c8a6b0b.m0a8a0a6f0a8a0a.k0b8a0a6f0a8a0a.k0d8a6d8a0a8a0a.k0a8a0a8g0b8a.k"
      "0a3d8c3cBb0a.i0a3bBb3aBd3aBd0a.h0a3aBc3aBd0a3aBc0a.i0b3b0aBe0a3a0b.j0a8a6a8a3aBe8a6b0a.j0a8a6a8a3cBb3a8b6a0a.j0a8a6a0a3bBc3a0a8a6a0a.j0a8a6a0a3bBb3b0a"
      "8a6a0a.j0a8a6a0a6aEe0a8a6a0a.j0a8a6b0aBe0a6b0a.k0a6b0aBb3aBb0a6b0a.l0b3aBb0a3aBb0b.m0a3bBa3a0a3aBb0a.n0a3bBa3a0a3aBb0a.n0a3bBa3a0a3aBc0a.l0a3bBb3a0a3a"
      "Bc0a.l0a3bBb3a0a3bEaBa0a.k0aEa0a6bEb8aEc6a0a.k0aEf8aEa6bEb0a.j0aEf8aEe0a.z.c" },
    { 24, 32, 0, 0,
      ".k0a.t0a.a0aEa0a.a0a.p0aEa0aEa4aEa0aEa0a.n0aEi0a.m0k.m0d6d0c.l0d6a0a6b0a6a0b.l0d6c8a6b0b.l0b8a0a6f0a8a0a.k0b8a0a6b8b6b0a8a0a.j0c8a0a8a6d0b8a0a.j0b8a0c"
      "8a6b0b3a0a8a0a.i0c3aBa0bBc3aBb0a3a0a.i0a3aBb3a0aBc3bBb0b.h0a6b3b0aBe0a6c0a.g0a8a6b0a3aBg0a6c0a.f0a8a6a0a.a3aBf0a.a0a8a6a0a.f0a8b0c3aBd3a0b6b8a0a.g0a8b"
      "6a8a3bBb3b8a6a8b0a.i0b6bEf6b0b.l0b3aBe9a0a.o0a3aBb3aBc0a.o0a3aBb0a3aBb0a.n0a3bBa3a0a3aBb0a.n0a3bBa3a0a3aBb0a.n0a3bBa3a0a3aBc0a.l0a3bBb3a0a3aBc0a.l0a3b"
      "Bb3a0a3aBc0a.l0a3bBb3a0a3bEaBa0a.k0aEa0a6bEb8aEc6a0a.k0aEf8aEa6bEb0a.j0aEf8aEe0a.e" },
    { 24, 32, 0, 0,
      ".i0a.t0a.a0aEa0a.a0a.p0aEa0aEa4aEa0aEa0a.n0aEi0a.m0k.m0d6d0c.l0d6a8a6b0a6a0b.l0d6c8a6b0b.l0a8a0b6f0c.k0a8a0b6a7aFc6a0a8a0a.k0a8a0b8a6a7b6a0b8a0a.j0a8a"
      "0d8a6b0b3a0c.i0c3aBa0bBd3aBb3a0a.i0a3aBb3a0aBd3bBa3a0a.f0b.a0a8a3c0aBe3a6a0b.f0a6a0a8a6a0a3aBg8a6a0a.g0a6a0b6a0b3aBf3a8a6a0a.f0a6c0a.b0aBe3b0a6a0a.f0a"
      "6b8a0a.b8a3cBa3b8a0a6a0a.f0a6c0a.b6aEf6a0a8a0a.g0c.c0a8a3aBd3a0b.n0a8a3aBa3aBc0a.o0a3bBa0a3aBb0a.o0a3bBa0a3aBb0a.n0a3bBb0a3aBb0a.n0a3bBb0a3aBc0a.m0a3b"
      "Bb3a0a3aBb0a.m0a3cBa3a0a3aBb0a.m0a3cBa3a0a3bEaBa0a.k0aEa0a6bEb8aEc6a0a.k0aEf8aEa6bEb0a.j0aEf8aEe0a.e" },
    { 24, 20, 0, 12,
      ".i0a.b0a.b0a.p0aEa0bEa0bEa0a.o6aEa0aEa4aEa0aEb.o0a6aEf0a.n0k.k0b6b0b6d0b8a.i0b6d0a6a0a6b0a6a0a8a0a.g0a8a6a8d0a6c8a6b0d.f0a8c0d6f0b8a6a0b.d0a8a3c0b8a0a"
      "6a8b6a0c8a0a6b0a.d0c8b0b8b6b0b3a0c6b0a.e0c8b0b8a3b8b0b.a0a8b0a.d0b3e8d3cBa0d.d0a3cBc3b8b3bBe0a.d0a3cBb3a0e3dBd0a.c0a3bBc3b0a.c0c3bBc0a.c0a3bBb3b0a.f0a"
      "3d0aEa0a.a0aEa0a6bEc0a.f0bEa7aEd0bEg0a.f0bEf0bEf0a.p" },
    { 24, 28, 0, 4,
      ".i0a.b0a.b0a.p0aEa0bEa0bEa0a.o6aEa0aEa4aEa0aEb.o0a6aEf0a.n0j.n0c8a6c0c.n0b8a0a6b0a6a0b.m0a8a0a8a6a8a6c0a8a0a.l0a8a0a8a6e0a8a0a.h0g8a6a8b6b0a8a0a.g0a8a"
      "6b8a0d8a6c0c8a0a.f0a8b0a8a0a3a0aBe0b3a0b.g0b.a0a3a0b3aBd3bBa3a0a.m0a3aBg6b0b.l0a3aBc3c8a6b8a0a.l0aBe0a6a0a8a6a8a0a.j0a3aEe0b.a0c.j0a3fBb0a.m0a3d0a3bBb"
      "0a.m0a3c0b3bBc0a.l0a3d0a3cBc0a.l0a3d0a3bBc0a.l0b3b6a0a3dBb0a.j0aEa0aEa6aEb0a3cBb0a.j0aEe0b3cBaEa0a.q0c6bEb0a.p0aEa0aEd0a.p0aEe0a.c" },
    { 32, 24, 0, 1,
      ".o0a.z.b0a.a0aEa0a.a0a.x0aEa0aEa4aEa0aEa0a.v0aEi0a.u0k.t0dFb0aFb0d.a0a.a0b.i0a.a0a.b0a8a0aFa0a8aFa0a8aFa0a8a0b6a0a6b0a.g0a6a0a6a0a.a0a8a0aFa0bFa0bFa0a"
      "8a0b6b8a6b0a.e0a6d0c8a0a6aFb8aFb6a0a8a0a6b8c6a0a.e0a6c8a0a8a0b8a6b0c6a0a8a0a8a6c8a6a0a.g0a6a8b0a6a8a3a0a8a6a8c6a3a0aBa6a8a0d.i0d8a6aBb8b6cBb3b0b.q0b8a"
      "3h0b.f0a.n0a8b3e0b.f0aEa0a.l0cEa8d0aBc0d.a0aEa0a.g0a.c0a3dEdBb3aBe0aEc0a.e0aEa0c3bBi3bBb3a0aEb6b0a.e0aEc0b3aBc3aBd3a0a3c0a7aEa6b0a.f0a6bEb7a0a3aBa0a3d"
      "0d3b6aEb6b0a.g0a6cEa6a0a3a0e.d0bEb6b0a.h0a6dEb0a.k0aEa6b0a.i0a6cEb0a.l0c.k0a6bEa0a.z.b0c.v" },
    { 24, 25, 0, 7,
      ".h0a.t0a.a0aEa0a.a0a.p0aEa0aEa4aEa0aEa0a.n0aEi0a.m0k.m0cFb0aFb0a8a0a.l0a8a0aFb0a8bFb0a8a0a.k0a8a0aFb0cFb0a8a0a.k0a8a0bFb0aFb0b8a0a.k0c8a0b6a0b8a0a8a0a"
      ".l0c6b0a6b8a0c.k0a3bBa8a0a6b8a3a0aBb0a.j0a3aBc3a0b3dBa0a.k0a8a6a0b8b0b8a6a0a.l0a8a6b3e6b0a.m0a8a6c8a6c0a.o0a8c6a8a6a0b.n0a3a0fBa0a.n0a3bBb0a3aBb0a.m0c"
      "3aBb0a3aBb0b.k0a3cBc0a3aBd0a.j0aEa3aBd0a3bBd0a.h0aEa6a3bBa0b.a0a3cBaEa0a.h0aEb7a0bEa0a.b0b3a7aEa0a.i0aEd0a.b0aEd0a.h" },
    { 32, 30, -8, 2,
      ".o0a.z.d0aEa0a.a0a.z.a0a4aEa0a6a0d.w0a6bEf0a.u0k.v0a8a6a0e8a0a.v0b6b0e8a0a.h0a.a0a.i0a8a6c0e8a0a.g0aFa0aFa0a.i0a6c0a8a0a8a0b8a0a.g0aEb0a.i0a8a6b0b8a0a"
      "8a0a8a0a.g0aFa0aEa0b.a0j3a0a8a0a8b0c.g0a.a0aEb0a6c0a6d0a3aBa3a0a8a0b8a0aBa0a.i0b8a6b8a0a8e3aBc8a0b8a0aBa0a.k0a8c0f3aBc0a3a0d8a0a.k0cEa0a.d0a3c0a3a0aBa"
      "0a6b0a.n0a.f0c3aBa3aBa0c.v0a3cBc0a.y0aEe0a.x0a3bBe0a.v0a3bBf0a.v0a3aBa3e0b.u0a3bBa0a3a0c3a0c.s0a3aBb3a0a3bBe0a.r0a3aBc3a0b3bBd0a.q0a3bBd0b3bBb3aEa0a.p"
      "0a3bBc3a0b3d0aEa0a.o0a.a0a3d0a.a0bEa0b6aEa0a.n0aEa0bEa0a6bEa0aEc7aEb0a.o0aEd7aEc0bEd0a.q0aEf0a.b0d.c" },
    { 32, 31, -8, 0,
      ".n0a.z.d0aEa0a.a0a.z.a0a4aEa0a6a0d.w0a6bEf0a.v0j.v0a8a6a0e8a0a.v0b6b0e8a0a.i0a.a0a.h0a8a6c0e8a0a.h0aFa0aFa0a.h0a6c0a8a0a8a0b8a0a.h0aEb0b.g0a8a6b0b8a0a"
      "8a0a8a0a.h0aFa0aEb0b.a0b.a0e3a0a8a0a8b0c.h0a.a0bEb0a6c0a6b0a3aBb0a8a0b8a0aBa0a.k0b8a6b8a0a8c3aBc8a0b8a0a3a0a.m0a8c0d3aBc0a3a0d8a0a.m0cEa0a.b0a3bBa0a3a"
      "0a3a0a6b0a.p0a.d0c3aBa3aBa0c.v0a3cBc0a.y0aEe0a.x0a3bBe0a.v0a3bBb3bBb0a.u0a3bBb3a0a3bBb0a.t0a3bBa3a0c3bBb0a.t0a3aBd0b3bBb0a.s0a3bBa3a0b.a0a3aBc0a.s0a3a"
      "7a6aEa0b3bBc0b.s0bEb0b3cBa3a0aEa0a.q0aEd0a.a0a3c6aEb0a.p0aEd0a.c0aEa0a7aEb0a.q0d.e0aEd0a.y0aEd0a.z.a0d.b" },
    { 32, 29, 0, 2,
      ".z.t0a.z.b0a.a0aEa0a.a0a.x0a6a0a6a4aEa0aEa0a.v0a6cEf0a.u0k.u0c8f0a8a0a.t0c8a0a6b0a6a0a8a0g.m0a8a0b8a6b8a6b0c8a6e0a.l0a8a0c6e0aBb8a6b0a8a6b0a.k0a8a0c6a"
      "8b6a7a3a0a3aBa8a0e6a0a.k0b3c0b3bBa3a0c.e0a.k0a8a0a3aBd0a3aBb0a.s0c3aBd0a3aBb0a.u0a3a6b3a0a3bBb0a.u0a8a6b0bEd0a.v0a6b0a3bBc0a.v0a6b0bBd3a0a.u0a6c0c3aBc"
      "0a.s0a3a0a8a6b0a.a0a3aBc0a.q0a3c0a6b8a0a.a0a3aBc0a.o0a3cBa0a6aEa6a0b3bBc3a0a.n0a3bBb3a0aEa0a.a0a3e0a.o0b3bBa3a0aEa0a.b0bEa6aEa0a.n0aEb6a3b0bEa0a.c0aEa"
      "7aEa0a.n0aEb7aEa0bFaEaFa0a.b0aEc0a.o0aEd0bFa0a.d0aEa0a.q0aEc0a.a0a.f0a.s0c.s" },
    { 24, 40, 0, -8,
      ".j0a.v0aFa0a.t0aFaEaFa0a.t0aEa0a.u0aEa0a.u0aEa0a.u0aEa0a.t0a6b0d.a0b.n0a6c0a4aEa0aEa0a.n0a6b0aEe0a.n0a8a6a0fEa0a.m0bEa0a6d8a0b.m0e6b0a6a0b.m0a8a6a0a6b"
      "8a6b0a8a0a.k0b8a6a0a6e0a8a0a.k0b8a6a0a6a8b6a8a0a8a0a.k0b8a6a0a6c8b0a8a0a.k0b8aBa0a8d0b8a0a.j0b3bBb8a3b0d8a0a.i0b3bBa0a3aBa3a0bBb0b.j0c3bBc3bBb0a.m0a3a"
      "Bd0a3b6b0a.l0a3aBd3a0b6c0a.k0aEa3aBb3b0a.a0a8b6a0a.i0b3aEe0a.a0a8a6c0a.h0a3bBd8a0a.b0b6b0a.h0a3aBg0a.b0a8a6a0a.h0a3aBc3cBb0a.b0b.i0a3aBb0c3bBb0a.l0a3a"
      "Bb0a.b0a3aBb0a.k0a3bBb0a.b0a3aBc0a.i0a3bBc3a0a.a3bBc0a.i0a3bBc3a0a.a3e0a.i0a3bBb3b0a.a0aEa6a7aEa0b.h0a3e0a.c0aEe0a.h0aEa6bEa0a.d0aEc0a.i0aEa7aEb0a.e0c"
      ".j0aEd0a.q0aEd0a.s0d.m" },
    { 24, 40, 0, -8,
      ".i0a.v0aFa0a.t0aFaEaFa0a.t0aEa0a.u0aEa0a.u0aEa0a.u0aEa0a.t0a6b0d.a0b.n0a6c0a4aEa0aEa0a.n0a6b0aEe0a.n0a8a6a0fEa0a.m0bEa0a8d0c.l0a8a0b8a0a6b0a6a0b.l0a8a"
      "6a0a6c8a6b0b.l0a8a6a0a6f0a8a0a.k0a8a6a0a6b8b6b0a8a0a.k0a8a6a0a8a6d8a0a8a0a.k0a8aBa0a8e0b8a0a.j0a3bBb0a8a3b0cBb0a.i0a3bBa0a3aBc0a3bBb0a.j0c3aBd3a0a3b6b"
      "0a.j0a3bBe3a0b6c0a.i0a3bBe3a0a.a0a8b6a0a.h0a3cBc3b0a.a0a8a6c0a.h0a3bBc3a0a.c0b6b0a.h0a3cBb3a0a.d0a8a6a0a.h0aEf0a.e0b.h0a3bBf0a.n0a3bBb3bBb0a.n0a3bBa3a"
      "0a3aBc0a.l0a3bBb3a0a3bBb0a.l0a3bBb0a.a0a3aBc0a.k0a3bBb0a.a0a3aBc0a.j0a3bBc0a.a0a3aBc0a.j0a3aBd0a.a0a3bBc0a.h0a3bBd0b3cBb3a0a.h0aEa3dBb0a3f0b.g0aEb7a6b"
      "3b0bEa6b7aEa0aEa0a.f0aEe0b.a0aEg0a.f0aEe0a.b0aEf0a.c" },
    { 32, 30, 0, 2,
      ".p0a.z.b0a.a0aEa0a.w0dEa0aEa4a0a.v0a6eEc0a.v0j.v0a8a0e8a6a0a.u0a8a0e8a6a0b.u0a8a0e8a6b8a0a.i0a.a0a.g0a8a0b8a0a8a0a8a6b0a.i0aFa0aFa0a.f0a8a0a8a0a8a0b8a"
      "6a8a0a.h0bEb0a.f0c8b0a8a0aBa0j.a0aEb0aFa0a.e0a3a0a8a0b8a0a3aBb0a6d0a6c0aEa0b.a0a.f0a3a0a8a0b8a3aBc8e0a8a6b8a0a.i0a8a0d3a0a3bBa3a0f8c0a.j0a6b0a3a0a3a0a"
      "3c0a.d0aEa0c.l0c3d0c.f0a.q0a3eBa0a.x0aEe0a.x0a3cBd0a.w0a3bBf0a.v0b3eBb0a.t0c3a0c3a0a3aBb0a.r0a3cBa3bBa0a3bBb0a.q0a3bBd0b3bBc0a.p0aEa3aBd0b3bBd0a.p0aEa"
      "0a3aBb3a0b3bBc3a0a.p0aEa6a0bEa0b.a0a3d0a.a0a.p0aEb7aEc0aEa6b0aEa0bEa0a.p0aEd0bEc7aEd0a.q0d.b0aEf0a.o" },
    { 32, 31, 0, 0,
      ".q0a.z.b0a.a0aEa0a.w0dEa0aEa4a0a.v0a6eEc0a.v0j.v0a8a0e8a6a0a.u0a8a0e8a6a0b.u0a8a0e8a6b8a0a.h0a.a0a.h0a8a0b8a0a8a0a8a6b0a.h0aFa0aFa0a.g0a8a0a8a0a8a0b8a"
      "6a8a0a.g0bEb0a.g0c8b0a8a0aBa0e.a0b.a0bEb0aFa0a.f0a3a0a8a0b8a0a3aBb0a6b0a6c0aEb0b.a0a.g0a3a0a8a0b8a3aBc8c0a8a6b8a0b.j0a8a0d3a0a3bBa3a0d8c0a.l0a6b0a3a0a"
      "3a0a3c0a.b0aEa0c.n0c3d0c.d0a.s0a3eBa0a.x0aEe0a.x0a3cBd0a.w0a3bBf0a.u0a3bBb0a3aBd0a.s0a3bBb0c3aBc0a.r0a3bBb0b3cBb0a.r0a3bBb0a.a0b3aBc0a.q0b3aBd0bEa6a7a"
      "3a0a.q0aEa0a3aBd0bEb0b.r0aEb6a3aBa3a0a.a0aEd0a.q0aEb7a0aEa0a.c0aEd0a.p0aEd0a.e0d.r0aEd0a.z.a0d.z" },
    { 24, 31, 0, 0,
      ".n0a.c0a.p0a.a0aEa0a.a0a6a0a.l0cEa0aEa4aEa0b6a0a.k0a6dEd0b6a0a.k0m.j0a8a0e8a6b0c.k0a8a0d8a6a0a6a0a.l0a8a0e8a6d0a.k0a8a0a8a0c8a6c0a.l0a8a0a8a0c8a6b0a.b"
      "0b.h0a8a0c8a0a8a0a8a0a.a0b6a0a.h0a8a0b3aBcFa0c6c0a.h0d3aBdFa0a6d0a.h0c3a0a3aBb6d8a7a8a0a.i0b3b0a3b8d0c.k0a3cBa8b0c.m0a3cBd0a.o0a8aEe0a.q0a3bBc0a.q0a3b"
      "Bd0a.p0b3cBc0a.o0a3a0a3cBb0a.o0b3a0b3aBb0a.o0a3a0b3bBc0a.n0aEa0a3bBd0a.o0bEa3aBd0a.o0aEb6a7aBb0a.p0aEe0b.q0aEf0a.q0aEd0a.s0d.j" },
    { 24, 27, 0, 0,
      ".n0a.a0c.p0a.a0aEa0a6c0a.l0cEa0aEa4aEa0a6b0a.k0a6dEd0a6b0a.k0h8a0b8a0a.j0a8a0e8a6b0a8a0a.k0a8a0d8a6a0a6a8a6b0a.i0a8a0e8a6d8a6a0a.i0a8a0a8a0c8a6c8a0b.j"
      "0a8a0a8a0d6b8a0a.k0a8a0c8a0aBb0a8a0a.l0a8a0b3a0a3aBc0a.n0a.a0a3a0a3cBa0a.p0a3b0bBa0a.p0a3dBb0a.p0a3dEa0d.n0a8aEcBe0a.m0a3eBe0a.l0b3d0a3bBb0a.l0a3a0d3b"
      "Bc0a.m0a3a0a3cBc0a.o0bEa3aBd0a.o0aEb6b3b0a.p0aEc7bEa0a.q0aEf0a.q0aEd0a.s0d.i" },
    { 24, 31, 0, 0,
      ".n0a.t0a.a0aEa0a.p0cEa0aEa4aEa0a.n0a6dEd0a.n0l.k0a8a0e8a6b0a6b0a.j0a8a0d8a6a0a6a0a8a6a0a.i0a8a0e8a6d8a6a0a.i0a8a0a8a0c8a6c8a6b0a.i0a8a0a8a0c8a6b0a8a6a"
      "0a.i0a8a0c8a0a8a0a8a0a8a6a8a6a0a.h0a8a0d3bBa0a8a6b8a6a0a.i0c3cBb8a6c0b.j0c3dBa8a6a8a0a.m0a3c0a8a0a8b0a.n0a3d8b0b.o0a3cBaEb0a.p0a8aEcBc0a.p0a3aBf0a.o0a"
      "3eBb0a.p0a3c0a3aBb0a.p0c3bBb0a.r0a3aBc0a.q0a3bBc0a.q0a3bBc0a.q0aEa6a3aBb0a.q0aEb6a7a0a.r0aEe0b.q0aEf0a.q0aEd0a.s0d.g" },
    { 24, 27, 0, 0,
      ".o0a.t0a.a0aEa0a.p0cEa0aEa4aEa0a.n0a6dEd0a.n0j.m0a8a0e8a6b0a.m0a8a0d8a6a0a6a0a.l0a8a0e8a6d0a.k0a8a0a8a0c8a6c0a.a0a.j0a8a0a8a0c8a6b0a.a0a6a0a.h0a8a0c8a"
      "0a8a0a8a0d6a0a.h0a8a0b8a0a3aBc0a6c0b.i0c3bBd6e0a.j0b3a0aBc0a8e0a.k0a3b0b8c0d.m0a3cEb8b0b.o0b3aBf0a.p0a3cBd0b.o0b3cBd0a.n0a3b0c3aBb0a.n0a3a0a3cBc0a.m0a"
      "6bEb3aBc0a.n0a6dEa0aBa0aEa0a.m0a6eEa0bEa0a.n0a6dEb0b.p0b6bEa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".z.g0b.a0a.r0bEb0aEa.q0aEa0aEa4aEb.p0cEc6b.o0aEc6d0a.o0d6a0a6a8a6a.o0a8a0b6e.o0a8a0d6c.p0c8a6a0d.d0b.i0a8a0a8a6e0d6a8a0a.h0a8a0a8a6a8a6gBa0b.g0a8a0f8b"
      "6dBb0a.g0b.a0a3d0b8d3aBa0a.j0b3a8a0f3c0a.k0b3a8b.d0c.l0a3aBc0a.c0c.l0a3bBc0c3aBb0a.k0a3cBc0a3bBc0a.k0c3b0a3bBd0a.k0aEc3cBd0b.k0a6aEb7bBb0a6aEb0a.k0a6b"
      "EcBa0a7aEb6a0a.l0a6bEc0aEc6a0a.m0a6aEb0aEc6a0a.o0c.a0d.d" },
    { 24, 27, 8, 0,
      ".j0d.t4aEc0a.sEa0aEa0aEa0a.r0eEa0a.q0a8a0dEa0a.p0a8a0b8a0aEa0a.pEa0a8a0bEa0b.p0aEd0c.j0a.e0f8a0a.i0a6a0a.f0d8a0a.i0a6a0fBa0b8a0b8a0a.i0a8a6d3a0c8a0d.h"
      "0a8a6d3b0aBb0a8a0a.a0a.h0a8e3d0aBa0c.j0d8c0bBb0a8a0a.l0a8a6aEcBb0c.k0a3dBcEb0a.k0b3bBh0a.j0a3cBh0a.k0a3bBb3a0f.l0a3aBa3a0b3a0a.q0a3a0a3a0aEd0a.m0aEa0c"
      "Eb6bEa0a.m0aEa0bEa6dEa0a.n0bEb6d0a.q0bEa6a0b.t0b.p" },
    { 24, 27, 0, 0,
      ".o0e.r0aEc4aEa0a.p0aEa0bEb0aEa0a.n0aEa0aEa0eEa0a.m0aEa0b8a0cEb0a.m0aEa0a8a0b8a0bEa0a.l0bEb0eEa0a.m0cEf0b.j0e8a0f8a0a.i0a8a6a0a3a0a8a0d8a0a8a0a.i0a8a3b"
      "Ba0f8a3a0a8a0a.h0a8a3aBb0e8a0aBb0b.i0a3aBa0a8a0bBa0bBc0a.i0a6a0b3a0aBe0a3a0b.j0a6a8a3aBf3a8a0a.l0a6aEaBeEb0a.l0a3bBaEeBb0b.k0a3bBg0a3aBa0a.j0a3cBg0c.k"
      "0b3b0d3bBb0a.l0c.c0c3a0b.k0a3c.d0a3a0aBa0a.j0aEb3b.d0a3aEb0a.i0aEd0a.e0aEb0a.i0b6aEb0a.e0aEa0a.k0b6a0a.g0a.m0b.m" },
    { 24, 31, 8, 0,
      ".e0a.c0a.r0a6a0a.a0aEa0a.a0a.o0a8a0b6a4aEa0aEa0c.l0a8a0b6cEe0a.k0m.l0c8a6b0e8a0a.m0a8a0a6b0d8a0a.l0a8b6c0e8a0a.l0a8a6c0c8a0a8a0a.i0b.b0a8a6b0c8a0a8a0a"
      ".i0a6a0b.a0a8a0a8a0a8a0c8a0a.h0a6c0c8a3cBa0b8a0a.h0a8a6c0a8a3dBa0d.h0a8b6e3bBa0aBa0c.i0c8a6cBb0aBb0b.m0c8b3aBc0a.p0a3dBc0a.p0a8aEe0a.p0a3cBb0a.p0a3dBb"
      "0a.o0a3cBc0b.o0a3bBc0aBa0a.o0a3bBa0bBa0b.n0a3cBb0bBa0a.n0a3dBb0aEa0a.n0a3dBaEa0b.p0a3b7a6aEb0a.p0bEe0a.o0aEf0a.q0aEd0a.s0d.j" },
    { 24, 28, 8, 0,
      ".i0a.s0dEa0a.a0a.o0a6d4aEa0aEa0c.l0a6b0a6cEe0a.k0a6b0j.k0a8a0b8b6a0e8a0a.k0a8a0a8a0a6b0d8a0a.j0a6a0a8a0a6c0e8a0a.i0a6a8a6b0a6b0c8a0a8a0a.j0b8a6b0a8a0c"
      "8a0a8a0a.l0a8a6b3b0a8a0c8a0a.l0a8a0a3bBa0d8a0a.m0a3cBa0aBa0d.m0a3aBc0aBa0a.a0a.o0a3a0bBb0a.q0a3bBd0a.n0d8aBd0a.m0a3eEd0a.l0a3eBe0a.l0a3bBb0aBd0b.l0a3c"
      "Bb0dBa0a.m0a3cBc0aBa0a.n0a3dBaEa0b.p0a3b6bEb0a.p0aEa7bEc0a.o0aEf0a.q0aEd0a.s0d.k" },
    { 24, 31, 8, 0,
      ".i0a.v0aEa0a.a0a.r0a6a4aEa0aEa0c.o0a6cEe0a.l0l.k0a6b0a8a6b0e8a0a.j0a6a8a0a8a0a6b0d8a0a.j0a6a8c6c0e8a0a.i0a6b8b6c0c8a0a8a0a.j0a6a8a0a8a6b0c8a0a8a0a.i0a"
      "6a8a6a8a0a8a0a8a0a8a0c8a0a.h0a6a8a6b8a0a3aBb0d8a0a.i0b6c8a3bBc0c.l0a8a6a8a3aBd0c.m0a8b0a8a0aBc0a.o0b8bBd0a.p0a8aEa3aBc0a.o0a3cEd0a.n0a3fBa0a.o0a3bBe0a"
      ".n0a3bBa0aBc0a.o0a3bBb0c.p0a3cBa0a.r0a3cBb0a.q0a3cBb0a.q0a3c6aEa0a.r0a7a6aEb0a.p0bEe0a.o0aEf0a.q0aEd0a.s0d.m" },
    { 24, 37, 8, -7,
      ".n0a.v0aFa0a.t0aFaEaFa0a.t0aEa0a.v0aEa0a.u0aEa0a.v0aEa0a.p0fEa6a0a.n0a6cEb0b6a0a.m0a6a4aEa0aEa0bEa0b.m0bEa0fEa0a.l0a8bEb0h.j0a8b0a6a0gEa0a.j0a8a6cEa0f"
      "Ea0a.j0a8a6c0aEa0dEa0a.l0a6b0a8a0bEc0b.g0c.b0a8a0b8a0e8a0a.g0a6b0a.a0c8a0c8a0d.g0a8a6b0c3a0d8a0b8a0a.h0a6d3bBa0c8a0b8a0a.h0a8a6b3bBb3a0b8a0e.h0a8b3bBb"
      "0aBa0a8a0c8a0a.i0f3b0b8a0c.k0a3a8a3d0a.a8a0c.j0a3cEc0a.b0b.a0a.i0a3cBd0a.c0a.k0a3bBd0a.o0a3bBd0b.o0a3bBa0d.p0a3bBb0b.q0a3cBc0a.q0a3cBbEa0a.p0a3c6bEb0a"
      ".p0a3a7aEd0a.p0aEe0a.q0aEc0b.s0c.o" },
    { 24, 37, 0, -7,
      ".h0a.v0aFa0a.t0aFaEaFa0a.t0aEa0a.u0aEa0a.u0aEa0a.u0aEa0a.t0a6a0b.a0a.a0a.p0a6c0aEa0aEa0a.o0a6cEa4aEc.o0a6b0aEc8a0a.o0a8a6a0aEa0a8a6a0a.o0a8a6a0b8a0a6a"
      "8a.o0a8a6a8a0a8a6c.o0a8a6a8a0a8a6b8a.o0a8a6b0a8b6b.d0a.j0a8a6b0a3a8b0a.d6a0a.h0a3b8a6a0a3cBa.d6a0a.h0a3cBa3aBc0a.d6a0a.i0a3c0aBd.d0a.k0c3aBc3a.q0a3bBc"
      "3a.q0a3cBc.r0a3cBaEa.r0aEdBb0a.p0a3dBc0a.p0a3dBb0a.q0b3cBb0a.r0a3cBa0a.r0a3cBa0a.r0a3bBb0a.q0b3bBa0a.q0aEb7b3a0b.p0aEc6a8a0aEa0a.p0aEf0a.q0aEd0a.s0d.f" },
    { 24, 32, 0, 3,
      ".z.i0a.a0a.e0a.l0a.a0aEa0b.e6a0a.i0bEa0aEa4aEa0a.e6a0a.h0a6cEe.e6a0a.h0i.e0a.h0a8a0d8a6c.n0e8a0a6b0a.m0f8a6b8a6a.m0a8a0a8a0b8a6d.l0a8a0b8a0b8a6a8b0a.l"
      "0c8a0a3c8a3bBa0a.m0b3bBb0a3aBc0a.m0a3bBb0a3aBd0a.l0a3aBb0a3bBd0a.l0f3bBbEaBa0a.k0a8a6b0a.a0aEcBc0a.j0a8a6b0a.a0a3cBc0a.k0a6b0a.b0a3cBc0a.j0a6b0a.c0a3c"
      "Bb0a.j0a8a0b.d0a3aBc0a.j0a8a6b0a.b0a3bBb0a.l0a6b0a.a0a3bBc0a.l0a8b6a0aEb6aBc0a.m0aEa0bEd0bEa0a.l0aEa0a.a0aEf0a.l0aEa0a.b0aEd0a.m0aEa0a.c0d.n0aEa0a.t0a"
      "FaEaFa0a.t0aFa0a.v0a.n" },
    { 24, 30, 8, 4,
      ".d0a.v0a6a0a.c0a.a0a.b0c.j0a6b0a.a0aEa0aEa0bEc0a.i0a6b0a.a0a6aEd0d.j0a6a0a.a0i8a0a.i0a8a6a0b8a0g8a0a.j0a6b0a8b6a0f8a0a.i0a8a6a0a8a0a6b0c8a0a8a0a.j0a8a"
      "6a0a6d0b8a0a8a0a.k0a6aBb0a6a0a8b0c8a0a.j0a3aBc3a8a0e8a0a.k0a3aBb0aBa3bBa0c8a0a.j0dBa0a3aBb0a.a0c.j0a3bBb0a3aBb0a.m0bEa3aBa0a8a3c0a.k0b3cEc0a8a6b0a.j0a"
      "3cBd3a0a8a6a0a.j0a3cBd3a0b8a6a0a.j0a3bBb3a0c.a0a8a6a0a.k0a3bBc0a.c0a6a0a.k0a3cBc0a.a0aEa6a0a.l0a3cBaEa0b8b6a0a.l0a3c6aEb0a8a6b0a.l0bEe0aEa0b.l0aEf0bEa"
      "0a.n0aEc0cEa0b.o0c.b0aEa0a.t0aFaEaFa0a.t0aFa0a.v0a.k" },
    { 32, 29, -8, 1,
      ".t0a.z.d0aEa.z.c0a6a4a.f0a.v0a6b.f0a.v0c.f8a0a.u0a8a6a.f8a0a.g0a.a0a.k0a8a0a.f0a8a0a.e0aFa0aFa0a.i0a8b6a.f0a8a0a.f0aEb0b.i0a8a6a0g8a0a.f0aFa0aEb0b.a0h"
      "8a0a6d0c8a0a.f0a.a0bEb0a6c0a6d0b6e0b8a0a.j0b8a6b8a0b8d0b8b6b0aBa0a.m0a8c0f.b0a8cBb0a.n0cEa0a.g0b3aBb0a.q0a.i0a3aBb0a.z0aEbBb0a.y0a3bBaEb0a.x0a3bBc0a.y"
      "0a3aBd0a.x0a3bBc0b.x0a3cBa0bBa0a.w0a3cBb0c.w0a3dBb0b.w0a3dBaEa0a.y0a3b7a6aEb0a.w0cEe0a.w0aEf0a.y0aEd0a.z.a0d.e" },
    { 32, 31, 0, 0,
      ".o0a.z.b0a.a0aEa0a.x0cEa0aEa4aEa0a.v0a6dEd0a.v0j.u0a8a0e8a6b0a.u0a8a0d8a6a0a6a0a.j0a.i0a8a0e8a6d0a.h0aFa0a.h0a8a0a8a0c8a6c0a.h0aFaEaFa0a.g0a8a0a8a0c8a"
      "6b0a.g0bEbFa0a.g0a8a0c8a0a8a0a8a0iEb0c.h0a8a0c3aBc6k0a.l0a3b0a3bBb6a8d0c6b8a0a.k0a3d0a3b8b0d.a0aEa0c.l0a3dBa0d.f0a.n0a3dBc0a.w0a8aEbBc0a.x0a3cEc0a.x0a"
      "3cBd0a.w0a3dBc0a.x0a3dBc0a.x0b3a0a3aBb0a.w0a3a0b3bBb0a.v0a3a0b3bBc0a.v0aEa0a3bBd0a.w0aEa3aBe0a.w0aEb6a7aBb0a.x0aEe0b.y0aEf0a.y0aEd0a.z.a0d.t" },
    { 24, 32, 0, 0,
      ".m0b.t0bEb0b.p0j.nEa0gEb.n0aEh0a.n0j.m0a8a0i.m0a8a0a8a0h.l0a8a0a8a0b8a0c8a0a.l0a8a0a8a0b8a0c8a0a.k0a8a0b8a0b8a0d8a0a.j0a8a0a3a0c8a0b3b0b.k0a3a0g3aBb0a"
      ".k0a3b0bBa0cBc0a.l0a3b0aBb0aBc0a.m0a8a3aBd3aBa6a0a.m0a6a3aBd3b8a6a0a.m0a3bBc3a0a8a6a0a.m0a8a3aBc3a0a8a6a0a.m0a8aEe0a8a6a0a.l0a3bBe0a8b0a.l0a3aBf0c.m0a"
      "3aBc3aBc0a.n0a3aBb3cBb3a0a.m0a3d0a3bBb0a.l0a3cBb0a3bBb0a.l0a3dBbEc0a.n0a3eEc0a.o0aEa6bEa0c.o0aEe0a.q0aEf0a.p0aEb0e.g" },
    { 24, 32, 0, 0,
      ".l0b.u0aEb0b.q0i.n0a6aEa0gEa.m0b6aEa6aEe0a.m0a8a0i.m0a8a0b8a0f.m0a8a0b8a0b8a0c.m0a8a0b8a0b8a0b8a0a.k0a8a0c8a0b8a0b8a0a.k0a8a0c8a0c8a0b8a0a.j0b3b0e8a0a"
      "3a0b.j0b3bBa0fBb0a.k0a3aBa3a0bBb0a3aBa0a.l0a8a3a0bBa3aBa0bBa0a.l0a6a8a3cBb3a8a0b.k0a8a6b0a3aBa3aBa3a0b.l0a8a6b0a3bBb3a0a.m0a6b8a0a8aEd0a.m0a6b0a3bBa3a"
      "Ba3a0a.m0a6a8a0a3aBa3aBc3a0a.m0c3bBa3aBb3a0a.n0a3dBc0a.o0a3eBb0a.o0a3c0a3bBa3a0a.n0a3c0a3d0a.n0aEc3bBc0a.n0aEc3bBc0a.o0cEa6bEa0a.r0aEe0a.p0aEf0a.q0dEb"
      "0a.e" },
    { 24, 32, 0, 0,
      ".m0b.t0b6b0b.p0j.n6a0g6b.n0a6aEa6aEa6aEa6b0a.n0j.m0a8a0i.m0a8a0a8a0h.l0a8a0a8a0b8a0c8a0a.l0a8a0a8a0b8a0c8a0a.k0a8a0b8a0b8a0d8a0a.j0a8a0a3a0c8a0b3a8a0b"
      ".k0a8a0g8a3b0a.k0a8b0b3a0c3a8a3a0a.l0a8b0a8a3a0a3a8a3a0a.m0a8a3a8a3a8a3a8a3a6a0a.m0a6a8a3a8a3a8a3b8a6a0a.m0a8b3a8a3b0a8a6a0a.m0a8c3a8a3a0a8a6a0a.m0a8a"
      "Ee0a8a6a0a.l0a8a3a8a3a8a3a8a0a8b0a.l0a8b3a8a3a8a3a0c.m0a8a3a8a3a8a3a8a3a0a.n0a8b3a8d3a8a0a.m0a8d0a8c3a0a.l0a8c3a8a0a8b3a8a0a.l0a8d3a8a6c0a.n0a8eEa6aEa"
      "0a.o0a6d0c.o0a6bEa6aEa0a.q0a6aEa6aEa6aEa0a.p0a6b0e.g" },
    { 24, 32, 0, 0,
      ".l0b.u0a8b0b.q0i.n0a6a8a0g8a.m0b6a8a6a8a6a8a6a8a0a.m0a8a0i.m0a8a0b8a0f.m0a8a0b8a0b8a0c.m0a8a0b8a0b8a0b8a0a.k0a8a0c8a0b8a0b8a0a.k0a8a0c8a0c8a0b8a0a.j0b"
      "8b0e8a0a8a0b.j0b8c0f3a8a0a.k0a8c0b8b0a3a8a0a.l0a8b0b8b3a0b3a0a.l0a6a8f3a8a0b.k0a8b6a0a8c3a8a0b.l0a8a6a8a0a8d3a0a.m0a6a8a6a0a8a6d0a.m0a8a6a0a8a3a8a3a8a"
      "3a0a.m0a8b0a8d3a8a3a0a.m0c8c3a8a3a8a0a.n0a8e3a8a0a.o0a8d3a8a3a0a.o0a8c0a8a3a8a3a0a.n0a8c0a8b3a8a0a.n0b6a0a8b3a8a3a0a.n0a6a0a6a8e0a.o0c8a6a8a6a0a.r0a6a"
      "8a6c0a.p0a6a0a6d0a.q0d6b0a.e" },
    { 24, 32, 0, 0,
      ".m0b.t0b8b0b.p0j.n8a0g8b.n0a8h0a.n0j.m0a8a0i.m0a8a0a8a0h.l0a8a0a8a0b8a0c8a0a.l0a8a0a8a0b8a0c8a0a.k0a8a0b8a0b8a0d8a0a.j0a8a0a8a0c8a0b8b0b.k0a8a0g8c0a.k"
      "0a8b0b8a0c8c0a.l0a8b0a8b0a8c0a.m0a8i0a.m0a8j0a.m0a8f0a8b0a.m0a8f0a8b0a.m0a8b6a8a6a8a0a8b0a.l0a8b3a8d0a8b0a.l0a8a3a8a3a8c0c.m0a8b3a8b3a8b0a.n0a8a3a8d3a"
      "8b0a.m0a8d0a3a8c0a.l0a8c3a8a0a8d0a.l0a8d3a8d0a.n0a8b3a8e0a.o0a8d0c.o0a8b6a8a6a0a.q0a8a6a8a6a8a6a0a.p0a8b0e.g" },
    { 16, 37, 0, 0,
      ".f0b.m0a6b0a.l0a8a6b0a.j0e6a0b.g0a6b0b6a0a6aEa0a.f0a6c0bEa4a0b.g0b6a0a8a0a6a0aEa0a.g0a6a0a6a0bEa0a.h0a6a0a8a0b6a0b.f0a6b0eEa0a.f0a8a6a0eEa0a.f0a8a6a0a"
      "8a0b8a0a.g0a8b3a0c8a0a.g0a8b3a0a8a0a8a.h0a8a3aBb0c.h0b3b0aBa0c.g0a3a0bBb0b8a.g0a3bBd0a8a.g0a3bBc3a0b.h0a3cEa0c.h0a6aEb3aBa0a.i0aEa3bBb0a.i0a3bBc0a.i0a"
      "3bBc0b.h0a3bBb0aBb0b.f0a3bBa0a3aBbEb0a.e0a3bBa0a3c6aEa0a.e0a3bBa0b3a7bEa0a.f0a3aBb0bEc0a.f0a3aBc3a0aEa0a.g0a3bBa3aEa0b.h0a3c6aEb0a.i0a3a7a6aEb0a.h0aEa"
      "0aEc0a.i0aEd0a.k0aEb0a.m0b.f" },
    { 16, 37, 0, 0,
      ".l0d.k0a6c0a.g0a.c0a6b0a.f0bEa0a.b0b8a.f0aEb0aEa0b6b0a.f0b4aEa0b6c0a.e0aEa0aEa0a8a0a6a0b.g0aEa0b6a0a6a0a.g0b6a0b8a0a6a0a.g0aEa0e6b0a.f0a6a0e6a8a0a.g0a"
      "8a0b8a0a6a8a0a.g0a8a0cBa8b0a.g0a8a0a8a0aBa8b0a.f0e3aBb8a0a.f0d3a0a3b0b.e0b8a0b3aBa0bBa0a.e0b8a0a3bBd0a.f0c3cBc0a.f0a.a0bEa3c0a.i0a3bEc0a.i0a3bBbEa0a.g"
      "0c3bBc0a.e0b3b0a3cBb0a.d0aEb3aBb0a3bBb0a.d0aEa6a3aBb0b3aBb0a.d0aEa7b3a0a.a0a3aBb0a.d0aEc0a.b0a3aBb0a.e0aEa0a.a0b3bBa0a.g0a.a0a3cBb0a.i0aEa3aBc0a.h0aEb"
      "6a3aBa3a0a.h0aEb6a7a3a0a.j0aEc0aEa0a.j0aEd0a.k0aEb0a.m0b.g" },
    { 24, 18, 0, 0,
      ".b0i.n0a6i0e.i0a8a6c8c6a3a6a0b6aEa0a.i0c6a0c3a6a0eEa0a.k0a.b0b6a4aEa0dEa0a.m0cEa0bEa0a8a0b.m0a6b0aEb0f.l0a6c0a6bEb0c.m0a6a0i.m0b8b0b8b0c.m0a8a0a6a0d8a"
      "0a.o0a8a6a3c8a0c.n0a8a3cBa8a0bEa0a.n0a8a0bEa3a0aEc0a.m0b3bBa0aBbEb0a.m0a3bBb0a3aEb0a.o0a3d0c.q0d.g" },
    { 24, 16, 0, 0,
      ".g0d.p0dBaEc0a.a0c.j0a3bBb0f8b0b.h0a3a0d6aEe0e.g0b6b0aEa0fEa0c.i0a6a0a6a0c8a0a8a0bEa0b.i0a6a0aEa0f8a0aEa0d.f0a6b0a6aEa0e8a0aEa0a8a0b.f0a6b0a6a0hEa0c.g"
      "0a8a0a6b0aEa0bEa0bEa0bEa0a.h0a.a0b6a4aEa0aEb6a0cEb0a.k0a6c0c3aBa0aEb0a.l0f8a3a0aEb0a.l0a8a6a8a6a0a6a8aEc0a.m0b8a0a8b0aEb0a.o0b.a0b.a0b.g" },
    { 24, 21, 0, 3,
      ".o0d.r0b6aEb0c.m0c6a0fEa0a.k0a8a0a6a0aEa0b8b0c.k0c6aEa0e8a0aEa0a.j0a3aBa7a6b4aEa0dEa0a.i0a3aBb0a6bEa0bEa0bEa0a.h0a8b3c6dEa0b6a0b.g0a8b6a0a3aBa8a6a0a6c"
      "Ea0c.f0a8b6a0b3aBd3a0d8a0a.e0a6c0d3aBd3bBb0a.f0a6b0a.a0b3cBb3a8a3c0a.g0b.c0a3b0a3b0a8a6b0a.m0a3c0d8a6a0a.n0d.b0a8a6a0a.t0a8a6a0a.t0a8a6a0a.s0a6a0b.s0a"
      "6c0a.t0a6b0a.u0b.e" },
    { 16, 27, 0, 5,
      ".g0a.l0a.a0aEa0a.a0a.h0aEa0aEa4aEa0aEa0a.f0a6aEh.f0j.f0c8a6c0d.e0b8a0a6b0a6a0c.d0a8a0a8a6a8a6c0a8a0b.c0a8a0a8a6e0a8a0b.b0b8a0a8a6a8b6a8a0a8a0b.b0a8a3a"
      "Ba0a8a6b8a0aBb8a0b.a0a3aBc3a8c3aBc0b.a0a3aBb3cBb3bBb0a.b0a6a8a3aBa0a3aBc3a6a8a0a.b0a6b8a0a3cBb0a6b8a0a.a0a6b8a0b8b3aBa0b6a8a0a.b0a8a6c0a3a8a3a0a.a0a8b"
      "0a.a0a6c0a3a8c0b6b8a0a.b0c3b0a3b0a.a0a6a8a0a.b0a3bBb3bBb0a.a0b.c0a3bBb0a3aBb0a.f0a3bBc0c.g0aEa6a3aBa3a0a.i0aEa7a6aEa0a.i0aEe0a.i0aEd0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0e6i0a.h0a6b0bEa3a6a8c6c8a0a.g0a6a0eEa3a0c6a0c.g0a6a0dEa4aEa0b.b0a.j0b8a0aEa0bEa0c.l0fEb0a6b0a.l0c6aEc0a6c0a.l0i6a0a.m0c8b0b8b0b.n0a8a0d6a0a8a0a"
      ".m0c8a3c6a8a0a.m0aEa0b8a3d8a0a.l0aEc0a3aEa0b8a0a.m0aEb3b0a3aBb0b.n0aEb3a0a3bBb0a.o0c3bBb0a.s0d.m" },
    { 24, 16, 0, 0,
      ".m0d.o0c.a0aEc3a0d.j0b8b0f3aBc0a.h0e6aEa6aEc0dBa0a.h0cEa0fEa0a6b0b.h0b6a0b8a0a8a0cEa0a6a0a.g0d6a0a8a0fEa0a6a0a.g0b8a0a6a0a8a0eEb0a6b0a.g0c6a0hEa0a6b0a"
      ".g0aEa0b6a0bEa0bEa0aEa6a0a8a0a.f0aEb0c6aEb0aEa4aEa0b.a0a.g0aEb0a3b0cEc0a.k0aEb0a3a8a0f.l0aEc8a6a0a6a8a6a8a0a.m0aEb0a8b0a8a0b.o0b.a0b.a0b.i" },
    { 24, 21, 0, 3,
      ".e0d.r0cEa6aEa0b.o0a6a0fEa0c.l0c8b0bEa0aEa0a8a0a.j0a6a0a8a0eEb0c.j0a6a0dEa4aEb7a3aBa0a.j0aEa0bEa0bEb6a0a3aBb0a.i0b6a0bEc6bBa3b8a6a0a.h0cEc6a0a6a8aBb0a"
      "8b6a0a.g0a8a0d3aBe0b8b6a0a.g0a3aBb3aBd3a0d6c0a.f0a3c6a3aBb3c0b.a0a6b0a.g0a8a6b0a3b0a3b0a.c0b.h0a8a6a0d3c0a.m0a8a6a0a.b0d.n0a8a6a0a.t0a8a6a0a.u0b6a0a.t"
      "0a6c0a.s0a6b0a.u0b.q" },
    { 16, 27, 0, 5,
      ".h0a.l0a.a0aEa0a.a0a.h0aEa0aEa4aEa0aEa0a.f0a6aEh0a.e0k.e0d8a6c0c.e0c8a0a6b0a6a0b.d0b8a0a8a6b8a6b0a8a0a.c0b8a0a8a6e0a8a0a.c0b8a0a8a6a8b6a8a0a8a0a.b0b8a"
      "3b0a8a6b8a0a3aBa8a0a.a0b3bBa3a8c3bBc0a.b0a3aBb3aBd3bBb0a.b0a8a6a3aBd0aBa3a8a6a0a.a0a8a6b0aBb3c0a8a6b0a.a0a8a6a0b3aBa8b0b8a6b0b8b0a.a0a3a8aBa0a6c8a0a.a"
      "0a8a6b0b8c3a0a6c0a.a0a8a6a0a.a0a3b0a3aBa0c.c0b.a0a3dBd0a.f0a3c0aBd0a.g0c3aBd0a.i0a3aBb6aEa0a.j0aEa6a7aEa0a.j0aEe0a.j0aEd0a.k0d.b" },
    { 24, 29, 0, 3,
      ".o0a.t0a.a0aEa0a.p0cEa0aEa4aEa0a.n0a6dEd0a.n0l.k0a8a0e8a6b0b7a0a.i0a8a0e8a6a0a6a0a6b0a.g0a8b0d8a0a8a6c8a0b6a.h0d8b0b8d6a0c.j0a8a0b3aBb6e0b.i0c3aBa3aBb"
      "6b0c7a0a.k0a3aBa0a3bBa0b.a0a7a0a.k0a3bBa0d.b0a7a0a.k0a3bBd0a.b0a7a0a.k0a3cBb0a.c0a7a0a.k0a3cEb0c.a0a7a0a.l0aEbBe0b7a0a.l0a3dBa3aBb0a7a0a.m0a3b0a3aBc0a"
      "7a0a.n0b3bBc0a7a0a.o0a3cBb0a7a0a.p0aEa6b3a0a7a0a.p0aEc8a0a7aEa0a.o0aEg0a.p0aEe0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".o0a.t0a.a0aEa0a.p0cEa0aEa4aEa0a.n0a6dEd0a.n0m.j0a8a0e8a6b0b7a0a.j0a8a0d8a6a0a6a0a6b0a.i0a8a0c8a0a8a6c8a0b6a.i0a8a0c8a0b8c6a0c.i0d8a3aBb6e0b.h0a8a0b3a"
      "Ba3aBb6b0c7a0a.h0d3aBa0a3bBa0a.b0a7a0a.i0a.a0a3bBa0c.c0a7a0a.k0a3bBb3aEa0d7a0a.k0a3cEbBd0a7a0a.l0a3aEa3aBa3bBc0b.m0a3c0a3bBb0b.n0e3bBa0b.o0b3cBb7a0a.p"
      "0a3d0a7a0a.p0aEa6a8aEa0a7aEa0a.o0aEg0a.p0aEe0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".h0a.v0aEa0a.a0a.r0a6a4aEa0a6a0c.o0a6bEf0a.l0l.k0a7a0b6b8a0e8a0a.j0a6b0a6a0a6a8a0e8a0a.i6a0b8a6c8a0a8a0d8b0a.g0c6a8d0b8b0d.h0b6e3bBa0b8a0a.j0a7a0c6b3b"
      "Ba3aBa0c.i0a7a0a.a0b3aBb0aBb0a.k0a7a0a.b0d3aBb0a.k0a7a0a.b0a3cBc0a.k0a7a0a.c0a3bBc0a.k0a7a0a.a0cEb3aBb0a.k0a7a0b3dBaEb0a.l0a7a0a3cBe0a.l0a7a0a3bBa3a0a"
      "3aBa0a.m0a7a0a3bBc0b.n0a7a0a3cBb0a.o0a7a0a3a6bEa0a.o0aEa7a0a8aEc0a.o0aEg0a.p0aEe0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".h0a.v0aEa0a.a0a.r0a6a4aEa0a6a0c.o0a6bEf0a.k0m.k0a7a0b6b8a0e8a0a.j0a6b0a6a0a6a8a0d8a0a.j6a0b8a6c8a0a8a0c8a0a.i0c6a8c0b8a0c8a0a.i0b6e3bBa8a0d.i0a7a0c6b"
      "3bBa3aBa0b8a0a.h0a7a0a.b0a3aBb0aBb0d.h0a7a0a.c0c3aBb0a.a0a.i0a7a0dEa3bBc0a.k0a7a0a3dEb3aBb0a.k0b3cBdEaBa0a.l0b3bBb0a3aBb0a.m0b3bBa0e.n0a7a3bBc0b.o0a7a"
      "0a3bBb0a.o0aEa7a0aEa8a6aEa0a.o0aEg0a.p0aEe0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".z.h0a.v0aEa0a.t0a6aEa0f.o0a6cEe0a.n0j.n0a8a6a0f8a0a.m0a8a6a0f8a0a.c0b.h0a8a6a0b8a0c8a0a.a0b6b.h0a8a0c8a0d8a0a6a0a8a6a.h0f8a0c8a0a8a0a8b.c0eBb0b8a0a8a"
      "0d3a0a.a0b.b0a6dBc8aBc0a8a0b8a0a.e0a6b8d3cBd8a0b8a.f0a6a8a0e8a3bBc0aBa0a.h0b.e0a3bBe0a.o0a3cBc0a.p0a8bEd0a.p0a8a3e0a.o0a3cBc3a0a.o0a3aBd3c0a.m0a3aBc3b"
      "0b3a0a.l0a3bBb3a0b3bBa0c.i0a3bBb3a0b3cBd0b.f0a3cBb3a0a.a0a3a0a3aBc3aEa0a.e0a3bBc0a.c0b3d0aEa0a.b0a.b0a3e0a.d0bEa0b6aEa0a.a0aEa0bEa0a6bEa0a.d0aEc7aEb0b"
      ".a0aEd7aEc0a.e0aEd0b.c0aEf0a.o" },
    { 24, 30, 0, 2,
      ".f0a.v0a6a0b.t0a6a0a6a0d.p0a6cEd0a.o0j.n0a8a6a0a8a0b8a0b.n0b6b0f.m0a8a6c0a8a0e.m0a6c0a8a0c8a0a.m0a8a6b0a8a0a8a0c.n0a8a0h.n0b3bBa0f.m0a3bBd0d.n0a3a6bBa"
      "0aBa0b.l0d6d0aBa0a.l0a6g0aBb0a.l0a8e0b3bBb0a.l0e3a0aEc0b.p0b3e0a.o0a3cBc3b0a.n0a3bBc3a0a3a0a.m0a3bBb3c0a3a0b.l0a3aBb3a0c3aBa3b0c.h0a3bBa3a0a.a0a3dBa3c"
      "0a.f0a3cBa3a0a.b0a3a0a3aBc3aEa0a.e0a3bBb3a0a.c0b3d0aEa0a.b0a.b0a3e0a.d0bEa0b6aEa0a.a0aEa0bEa0a6bEa0a.d0aEc7aEb0a.b0aEd7aEc0a.e0aEd0a.d0aEf0a.o" },
    { 32, 28, -8, 4,
      ".j0a.z.d0a6a0a.a0a.z.a0a4a6a0a6a0d.w0a6dEd0a.v0j.v0a8a6b0a8a0c8a0a.u0a8a0a6b0a8a0d.t0a8b6c0f8a.t0a8a6c0a8a0f.t0a8a6b0a8a0a8a0d.n0nBc0a.k0c6dBb3a0b7a3a"
      "0bBe0a.i0a6d8d3c0a8a3a0aBa0aBd6a0a.h0a6b8a6a0e3b0a3b0a3a0bBb6c0a.h0d.e0d3e0b8a6b0a.u0a3f0a8a6a0a.v0b6aEb0a8a6b0a.v0a3d0a8a6b0a.u0a3bBc3a0b6a0a.t0a3bBc"
      "3bBa0b.u0a3bBa3c0aBa8a0c.r0a3bBb3a0b3bBd0b.p0a3bBb3a0a.a0a3bBdEa0a.o0a3bBa3b0a.b0a3d0aEa0a.m0a.a0b3d0a.b0bEa0b6aEa0a.l0aEa0bEa0a6bEa0a.a0aEc7aEb0a.m0a"
      "Ed7aEc0a.b0aEd0a.o0aEf0a.n" },
    { 24, 30, 0, 2,
      ".m0a.t0a.a0aEa0a.o0dEa0aEa4a0a.n0a8a6bEe0a.n0j.m0a8a0b8a0b8a6b0a.i0b.b0a8a0d8a6a0a6a0a.i6b0b8a0e8a6d0a.h6b0h8a6c0a.i8b0a.a0b8a0c8a6a8a0b.i0a6a8a0e8a0g"
      ".h0a8a6b8a3aBa0a8a0a3c0aBa3a0e.d0a8a6bBc0bBg6d0a.d0a8c3c0aBd0a3a8d6b0a.d0c3b0aBe8a0e8a6a0a.g0b3bBd0a.e0b.i0a3bBd0a.p0b8aEd0a.p0a3cBc0a.p0a3cBd0a.n0a3e"
      "Bc0a.n0aBa0b3cBc0a.k0cBa3b0a3cBc0a.i0a3aBb0a3c0a3cBb0a.h0aEa3aBc3b0c3bBc0a.g0aEa0a3d0a.b0a3bBc0a.g0aEa6a0bEa0b.b0a3dBa0a.b0a.e0aEb7aEc0a.b0aEa6b0aEa0b"
      "Ea0a.e0aEd0a.c0aEc7aEd0a.o0aEf0a.b" },
    { 24, 30, 0, 2,
      ".r0a.u0bEa0a.p0dEa0aEa0a.o0a6cEd0a.n0a8a0h.m0a8a0f8a6a0a.m0a8a0c8a0a8a6a0b.l0a8a0f8a6c0a.k0e6c0a6b0a.k0a8a0b8a0a8a6b0a6b0a.k0e8c0b8a0a.k0f6b0a3a0b.n0a"
      "3a0a8a6a0aBb0a.o0a3a8a6b0aBb0b.n0a3a8a6b0aBa0a6b0a.m0b6b0aBb0a8a6a0a.n0c3aBb0c.n0a8a6bEc0a.p0a3cBd0a.o0a3cBe0a.m0aBa3a0a3bBd0a.m0aBa3a0a3cBc0a.i0dBb3b"
      "0b3bBc0a.h0aBd3d0b3bBb0a.g0aEa3aBb3c0b.a0a3bBc0a.f0aEa0a3d0a.c0a3cBb0a.f0aEa6a0bEa0b.c0a3cBa0b.a0a.e0aEb7aEc0a.b0aEa6b0aEa0bEa0a.e0aEd0a.c0aEc7aEd0a.o"
      "0aEf0a.b" },
    { 32, 27, 0, 5,
      ".t0b.z.b0c6a0a.x0f6aEa0a.v0a6eEc0a.u0k.u0a8a0f8a6a0a.u0f8a0a8a6a0a.u0a8a0a8a0b8a0a8a6a0a.t0b8a0d8a0b8a0a.q0d8a0j.o0b6a0a3a0f8a0aBa3b0c.l0a6b0a3a8a3a0c"
      "8a0c3aBb6c0e.g0a8b0a8a3a0b3a0b3a0a3b0a8b6g0a.g0d8a3c0a3b0f8e6b0a.j0a8a3e8a0a.e0e8a6a0a.j0a6bEc8a0a.k0b.j0a8a3bBd0a.w0a3a0a3cBc0a.u0aBa3a0a3eBb0a.p0dBb"
      "3b0a3dBc0a.n0aEaBd3d0a3a0a3aBc0a.m0aEa6a3aBb3a0a3b0a.a0a3bBc0a.m0aEa6a3d0c.a0b3aBc0b.m0aEb7a0c.c0a3bBd0aEa0a.l0aEe0a.d0a3bBa3aEc0a.m0aEc0a.d0aEa6c7aEc"
      "0a.v0aEg0b.j" },
    { 24, 32, 0, 0,
      ".j0aEa0c.r0a6a4aEa0aEa0c.o0a6bEf0a.b0a.k0j.a0a6a0a.j0a8a6b0a8a0f6a0a.j0a8a0a6b0g6a0a.i0a8b6c0a8a0e8a0a.j0a8a6c0a8a0a8a0a8a0a8a0a.k0a8a6b0c8a0b6a0a.l0b"
      "8a0a8a0a8a0b3a8a0a.m0b8a0a3b8a3b0a.m0a3b0a3aBc0b.n0a3b0aBd0a.n0a3b8a0bBb0a.n0b3a0b8a6c0a.m0a8c6e8a0a.m0a8a6b0f.o0cEc3b0a.o0a3aBdEb6a0a.m0a3aBc3bBb3a0a"
      ".m0a3aBb3a0a3bBb0a.l0a3aBb3a0c3aBc0a.k0a3aBc0a.a0a3aBd0a.j0a3aBd0c3aBd0a.i0a3bBb3a0a.a0a3bBd0a.h0a3d0aEa0a.a3bBc3aEa0a.h0b7a6bEa0a.a0a3d0aEa0a.h0aEe0a"
      ".b0c6aEb0a.g0aEe0a.c0aEa7aEc0a.h0aEc0a.d0aEd0a.j0c.f0aEb0a.u0b.d" },
    { 24, 31, 0, 1,
      ".g0aEa0c.r0a6a4aEa0aEa0c.o0a6bEf0a.n0j.n0a8a6b0a8a0d.n0a8a0a6b0e.m0a8b6c0a8a0d.m0a8a6c0a8a0a8a0b.n0a8a6b0c8a0a8a.m0c6a0a8a0f.j0bBa0a8a0c3aBa0a3bBa0b.f"
      "0b8bBb0a3a0a3bBa0a3aBc0d.b0a8b6c3a0a8a3cBa0a3aBb6d8a0b8a6a0d3a0a8a3bBc0aBb8c6b0b6b0a.c0b8a3bBb3a8a0e6b0b8a0a.e0a8a3d0c.d0b.b0a.f0a8a3dBa3a0a.o0aEf0b.n"
      "0a3bBe3a0a.n0a3aBb3cBc0a.l0a3bBb3a0a3bBc0d.h0a3aBb3a0a.a0a3bBeEa0a.g0a3aBb3a0a.b0a3bBd0aEa0a.f0a3aBc3a0a.b0a3bBb3a0aEa0a.f0a3bBb3a0a.c0a3d6aEa0a.f0a3d"
      "0aEa0a.b0a3b0a7aEb0a.g0a3a0b6aEa0a.c0aEd0a.i0aEa7aEb0a.d0aEb0a.j0aEd0a.e0b.j0aEd0a.s0d.l" },
    { 24, 32, 0, 0,
      ".m0a.t0a.a0aEa0a.i0c.d0cEa0aEa4aEa0a.h8a6b0a.b0a6dEd0a.h6c0a.b0j.h8a6a0a6a0b8a0e8a6b0a.h0e8a0e8a6a0a6a0b.g8a6a0a8b0f8a6d0f.b0a6b0d8a0c8a6c0a6f0a.a0a8a"
      "6b0c8a0c8a6b0a3a8c6a8a6b0a.a0a6d3a0a8a0a8a0a8a0a3aBa0f6a0a.a0a8a6c0aBb0b6aBb3a0a.f0a.c0a8b0a3aBg0b.k0c3bBf3a0a.m0b3b0aBd3a0a.o0b3bBb3b0a.p0a3f0a.o0a3c"
      "Ed0a.o0a6aEbBe0a.n0a3aBc3bBc0a.m0a3aBc0a3bBb0a.l0a3aBc0a.a0a3aBc0a.j0a3aBd0a.a0a3aBc0a.i0a3bBc0a.a0a3bBc0a.h0a3bBd0a.a0a3bBc0a.g0aEa3bBc3a0bEa0a3bBa3a"
      "0a.g0aEa0a3bBa3a0a.a0aEa6b7a0b.h0aEb6a0c.b0aEe0a.h0aEc7aEa0a.c0aEe0a.h0aEd0a.d0aEc0a.j0aEb0a.f0c.l0b.q" },
    { 32, 30, 0, 2,
      ".q0bEa0a.x0dEa0aEa0a.w0a6cEd0a.w0i.v0g8a6a0a.v0a8a0d8a6a0b.u0a8a0e8a6c0a.s0b8a0e8a6b0a.s0b8a0d8a0a8a6b0a.r0b8a0c8a0a8a0b8a0a.r0a3a0c3b0cBb0l.i0a3a0a3b"
      "Bb0cBb0a6j0a.i0b3aBb0a3bBb0a8a6e8b6b0a.j0a8a3aBc0a3b0a8f0e.k0a6aEaBd0i.n0b3aBbEdBb0a.q0c3bBj0a.o0a3cBf0b3aBd0a.n0a3aBe3a0b.b0a3bBc0a.l0aEa0a3aBc0b.e0a"
      "3aBd0a.k0aEa6a0a3c0a.f0a3bBd0a.j0aEb7aEa0b.g0a3bBd0a.j0aEd0a.i0a3bBb3a0a.j0aEc0a.j0aEa0a3b0a.l0aEa0a.k0aEa6b0aEa0a.l0a.l0aEb7aEb0a.z0aEe0a.z0bEb0a.z.c"
      "0b.z.p" },
    { 24, 34, 0, 0,
      ".h0b.u0a6b0a.t0a6c0b.r0a6b0bEa0a.a0a.o0a8a6a0a6a4aEa0aEa0a.n0b6a0aEf0a.m0a8a6a0h.m0a8a6a0a8e0a8a0a.l0a8a6a0b6b0a6a0a8a0a.l0a8a6a0a6b8a6b0a8a0a.l0a8a6a"
      "0a6e0a8a0a.l0a8aBa0a6a8b6a0b8a0a.k0a3bBb8a3b0a8a0b8a0a.j0a3bBa0a3aBa3a0bBb0b.j0c3bBc3bBb0a.l0b3aBd0a3b6b0a.l0a3aBd3a0b6c0a.k0aEa3aBb3b0a.a0a8b6a0a.i0b"
      "3aEe0a.a0a8a6c0a.h0a3bBd8a0a.b0b6b0a.h0a3aBg0a.b0a8a6a0a.h0a3aBc3cBb0a.b0b.i0a3aBb0c3bBb0a.l0a3aBb0a.b0a3aBb0a.k0a3bBb0a.b0a3aBc0a.i0a3bBc3a0a.a3bBc0a"
      ".i0a3bBc3a0a.a3e0a.i0a3bBb3b0a.a0aEa6a7aEa0b.h0a3e0a.c0aEe0a.h0aEa6bEa0a.d0aEc0a.i0aEa7aEb0a.e0c.j0aEd0a.q0aEd0a.s0d.n" },
    { 32, 29, 0, 2,
      ".z.t0a.z.b0a.a0aEa0a.a0a.x0a6a0a6a4aEa0aEa0a.v0a6cEf0a.u0k.u0c8f0a8a0a.t0c8a0a6b0a6a0a8a0g.m0a8a0b8a6b8a6b0c8a6e0a.l0a8a0c6e0aBb8a6b0a8a6b0a.k0a8a0c6a"
      "8b6a7a3a0a3aBa8a0e6a0a.k0b3c0b3bBa3a0c.e0a.k0a8a0a3aBd0a3aBb0a.s0c3aBd0a3aBb0a.u0a3a6b3a0a3bBb0a.u0a8a6b0bEd0a.v0a6b0a3bBc0a.v0a6b0bBd3a0a.u0a6c0c3aBc"
      "0a.s0a3a0a8a6b0a.a0a3aBc0a.q0a3c0a6b8a0a.a0a3aBc0a.o0a3cBa0a6c0b3bBc3a0a.n0a3bBb3a0a6a0a.a0a3e0a.o0b3bBa3a0b.c0bEa6aEa0a.n0aEb6a3b0a.f0aEa7aEa0a.n0aEb"
      "7aEa0a.g0aEc0a.o0aEd0a.g0aEa0a.q0aEc0a.h0a.s0c.s" },
    { 24, 32, 8, 0,
      ".i0a.v0aEa0a.a0a.r0a6a4aEa0aEa0c.d0b.i0a6cEe0a.b0a6b0a.h0j.b0a6c0a.g0a8a6b0e8a0a.a0a8a6b0a.g0a8a0a6b0d8a0a.a0b8a0b.f0a8b6c0e8a0c6a0a.d0a.c0a8a6c0c8a0a"
      "8a0a8a6b0a.c0a6a0b.b0a8a6b0c8a0a8a0a6b0a.d0a6b8a0a.b0a8a0a8a0a8a0b8a0a3a0b.d0a6c0d3b0aBb0f.e0a6b0a8a6a0a3aBf0b8a0a.g0a8b6b3aBh0b.i0a8a6a0a3aBg0a.l0c3c"
      "0aBc0a.o8a0c3aBc0a.n0a3a6aEe0a.n0a3eBb0a.n0a3eBb0a.o0a3cBc0a.o0a3cBc0a.p0a3bBb0b.q0a3bBc0a.p0a3cBc0a.p0a3dBaEa0a.q0a3b7a6aEb0a.p0bEe0a.o0aEf0a.q0aEd0a"
      ".s0d.z.n" },
    { 24, 31, 0, 1,
      ".l0a.v0a6a.f0a.o0a6a.fEa0a.n0b.f0b.n0a8a.f0a8a0a.m0b.f0a8a0a.l0a8b.f0b8a0a.l0a8a.f8a0a8a0a.k0c.a0d.a8a0a8a0a.d0k6d0c8a0a.c0a8a6g0c6g0c.a0a8a6c0c8c0c6g"
      "Ba0a.b0c6a0g.b0a8b6b8aBb0a.e0a.j0b3bBa0c.q0a6aBd0a.q0a3aEd0a.p0a3dBb0a.p0a3dBb0a.o0a3cBc0a.p0a3bBc0a.q0a3bBa0b.q0a3cBb0a.q0a3dBb0a.p0a3dBaEa0a.q0a3b7a"
      "6aEb0a.q0aEe0a.o0aEf0a.q0aEd0a.s0d.z.z" },
    { 32, 32, -8, 0,
      ".z.z.b0a.z.b0a.a0aEa0a.x0cEa0aEa4aEa0a.o0b.e0a6dEd0a.b0a.k0a6b0a.d0j.a0a6a0a.j0a6b0a.c0a8a0e8a6b0a.a0a6a0a.j0a6b0a.c0a8a0d8a6a0a6a0a.a0a6a0a.j0a8a6a0a"
      ".b0a8a0e8a6d0a.a0a.l0a8a0b.a0a8a0a8a0a8a0a8a6c0a.o0a8a0a6a0b8a0c8a0a8a6b0a.q0a8a6b8a0a3c0a8a0a8a0b.r0a8a6cBc3a0bBb0a.s0a8a6bBe0aBc0a.s0b8a3c0a3aBd0a.u"
      "0d3bBd0a.w0a3eBb0a.x0a8aEe0a.y0a3bBc0a.y0a3bBd0a.y0a3cBc0a.y0a3cBb0a.z0b3aBc0a.z0a3bBb0a.y0a3bBd0a.x0aEa3aBd0a.w0aEb6a7aBb0a.x0aEe0b.y0aEf0a.y0aEd0a.z"
      ".a0d.z.k" },
    { 32, 32, 8, 0,
      ".n0a.z.b0a.a0aEa0a.x0cEa0aEa4aEa0a.v0a6dEd0a.v0j.u0a8a0e8a6b0a.u0a8a0d8a6a0a6a0a.t0a8a0e8a6d0a.s0a8a0a8a0a8a0a8a6c0a.t0a8a0c8a0c6a0a.t0d8a0b3aBb0m.h0a"
      "8a0b8a0b3aBd6l0a.g0e3cBc6d8f6b0a.i0a3b0a3a0a3d8d0h.j0a3cBa3a0i.p0a3dBd0a.v0a3cBc3a0a.w0a8a3e0a.x0a8aEe0a.y0a3bBc0a.y0a3bBd0a.y0a3cBc0a.y0a3cBb0a.z0b3a"
      "Bc0a.z0a3bBb0a.y0a3bBd0a.x0aEa3aBd0a.w0aEb6a7aBb0a.x0aEe0b.y0aEf0a.y0aEd0a.z.a0d.s" },
    { 24, 32, 0, 0,
      ".z.i0a.o0b.c0a.a0aEa0a.m0a6b0a.a0aEa0aEa4aEa0b.d0a.e0a6c0c6aEe0a.c0a6a0a.d0a8a6a0k.c0a6a0a.e0d8a0c8a6c0a.c0a6a0a.e0a8a6a0d8a0a6b0b.d0a.f0a8a6b0a8a0a8a"
      "6b8a6a0a.l0a8a6a0a8a0a8a6d0a.l0a8a6b0b8a6a8b0b.m0a8a6a3aBa0a8a3bBa0a.m0b8a3aBb0a3aBc0a.l0a3bBc0a3aBc0a.m0a3c0a3bBd0a.m0e3bBc0a.q0a3bBbEaBa0a.q0aEcBc0a"
      ".p0a3cBd0a.p0a3cBc0a.q0a3cBb0a.r0a3aBc0a.q0a3bBc0a.p0a3bBc0a.p0aEb6aBc0a.p0aEd0bEa0a.p0aEf0a.q0aEd0a.s0d.z.z.z" },
    { 24, 29, 0, 3,
      ".k0a.t0a.a0aEa0a.f0a.k0aEa0aEa4aEa0a.d0a6a0a.i0b6aEe0a.c0a6a0a.i0i.c0a6a0a.h0a8a0c8a6c0a.d0a.i0d8a0a6b0b.m0a8a0a8a0a8a6b8a6a0a.l0d8a0a8a6d0a.k0b8a0d8a"
      "6a8b0b.m0b3bBa0a8a3bBa0a.n0a3aBc0a3aBc0a.m0bBc0a3aBc0a.m0a8a0a3a0a3bBd0a.l0a8a6b0b3bBc0a.l0a8a6b0b3bBbEaBa0a.l0a6b0a.a0aEcBc0a.k0a6b0a.a0a3cBd0a.j0a6b"
      "0a.b0a3cBc0a.j0a8a6b0a.b0a3cBb0a.k0a6b0a.c0a3aBc0a.k0a6b0a.b0a3bBc0a.k0a8a0a.b0a3bBc0a.m0a.b0aEb6aBc0a.p0aEd0bEa0a.p0aEf0a.q0aEd0a.s0d.z.d" },
    { 24, 32, 8, 0,
      ".z.g0a.v0d.a0c.d0b.i0aEa0aEa0bEc0a.b0a6b0a.h0a6aEd0d.b0a6c0a.g0i8a0a.a0a8a6b0a.g0a8a0g8a0a.b0a8a0a.h0a8b6a0f8a0c8a0a.d0a.c0a8a0a6b0c8a0a8a0a8a6b0a.c0a"
      "6a0c8b6d0b8a0a8a0a6b0a.d0a6c0b8a0b8a0a8b0dBa0a.e0a6c0c3c0f8a0b.e0a8b0a6cBc3a0aBb0c8a0a.f0a8a6cBi0b8a0a.g0a8b3d0aBd0a.a0b.i0f3aBc0a.o8a3dBc0a.n0a3a6bEd"
      "0a.m0b3eBb0a.m0a3fBc0a.l0a3dBd0b.m0a3cBd0a.o0a3cBb0b.q0a3cBb0a.q0a3dBb0a.p0a3dBaEa0a.q0a3b7a6aEb0a.p0bEe0a.o0aEf0a.o0aEf0a.q0f.z.m" },
    { 24, 29, 8, 3,
      ".k0a.p0a.e0c.b0c.i0a6a0a.c0aEa0aEa0bEc0a.h0a6b0a.b0a6aEd0d.h0a6b0a.b0i8a0a.h0a6a0a.b0a8a0g8a0a.h0a8a6a0a.a0a8b6a0f8a0a.g0a8a6b0b8a0a6b0c8a0a8a0a.g0b6c"
      "8b6d0b8a0a8a0a.h0a8a6aBb8a0b8a0b8a0e.g0a3aBc0aBa3a0g8a0a.g0a3bBf3c0c8a0a.h0a3b0aBg3a0a8a0a.j0bBc3c0aBb0b.k0a3aBa3d8a3aBb0a.k0a3a6a3d8a0a3aBa6a0a.j0a3c"
      "6aEc6a0a8a6b0a.i0a3dBd0b8a6b0a.h0a3dBd0a.a0a6b0a.i0a3bBd0b.b0a6b0a.i0a3cBa0c.c0a6b0a.i0a3cBc0a.b0a8a6b0a.j0a3cBaEa0a.b0a8a6a0a.k0a3b7a6aEb0a.a0a8a6a0a"
      ".j0cEe0a.b0a6a0a.i0aEg0a.d0a.k0aEe0a.r0e.z.m" },
    // ---- skin 2: green one-eyed alien ----
    { 24, 32, 0, 0,
      ".z.z.z.z.e0d.s0a2aAc0a.q0a2aAbFc0a.o0a2aAbFb0bFa0a.n0a2aAbFa0cFa0a.m0a2bAbFa0cFa0a.m0a2bAcFc0a.n0a2aAb0a2aAb0a.n0a2bAc0c.o0a2bAc0a.p0a2cAb0a.q0a2bAc0a"
      ".q0a2bAc0a.p0a2cAd0b.m0a2eAa2aAc0a.l0a2cAh0a.j0a2cAa8aAf8aAa0a.i0a2cAa0a2aAe0aAa0a.i0a2cAa8a0f2aAa0a.i0a2cAa2a0bFb0bAb0a.i0a2dAa2a0aFb0aAb0a.k0a2dAe2a"
      "0a.m0b2g0a.o0a2bAa0a2a0aAb0a.n0a2bAa0bAc0a.m0a2bAa0aAb0a2aAa0a.m0a2bAd0c.n0a2eAa0a.j" },
    { 24, 30, 0, 1,
      ".z.z.j0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFb0b.o0a2aAcFa0c.n0a2bAcFa0c.n0a2bAdFb0a.n0a2aAb0a2aAb0a.n0a2bAc0c.o0a2bAc0a.q0a2bAb0a.q0a2bAc0a.q0a2bAc0a.q0a2b"
      "Ad0b.n0a2dAe0a.m0a2eAe0a.k0a2eAa8aAd0a.k0a2eAa0a2aAd0a.j0a2dAb8a0f.j0a2dAb2a0bFb0a.k0a2eAb2a0aFb0a.l0a2fAc2a0a.l0b2h0a.l0a2cAa0a2c0b.m0a2bAa0e.p0a2aAb"
      "0aAa0a.q0a2aAb0a2aAa0a.q0c2bAa0a.i" },
    { 24, 30, 0, 2,
      ".z.z.j0d.s0a2aAc0a.q0a2aAbFc0a.o0a2aAbFb0c.o0a2aAbFa0d.n0a2bAbFa0d.n0a2aAdFc0a.n0a2aAb0a2aAb0a.n0a2bAc0c.o0a2bAc0a.q0a2bAb0a.q0a2bAc0a.q0a2bAc0a.q0a2b"
      "Ad0b.n0a2dAe0a.m0a2cAg0a.k0a2cAb8aAf0a.j0a2cAb0a2aAe0a.j0a2cAb8a0g.j0a2cAb2a0cFb0a.k0a2dAb2a0bFb0b.k0a2cAg2a0a.k0b2dAd2a0a.k0a8b0a2g0a.l0a8a2b0a2bAa0c"
      ".n0a2b0a2bAa0aAb0a.n0b.a0a2bAc0a.q0a2dAa0a.f" },
    { 24, 32, 0, 0,
      ".z.z.z.f0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFb0b.o0a2aAcFa0c.n0a2bAcFa0c.n0a2bAdFb0a.n0a2aAb0a2aAb0a.n0a2bAc0c.o0a2bAc0a.q0a2bAb0a.q0a2bAc0a.q0a2bAc0a.q0a"
      "2bAd0b.n0a2dAe0a.m0a2dAf0a.k0a2eAa8aAd0a.k0a2dAb0a2aAd0a.j0a2dAb8a0f.j0a2dAb2a0bFb0a.k0a2dAc2a0aFb0a.k0a2eAf0a.l0a2eAc2a0a.n0b2e0b.o0a2bAb0a2a0a.o0a2b"
      "Ab0c.p0a2bAa0aAb0a.p0a2cAd0a.p0a2dAb0a.j" },
    { 24, 29, 0, 2,
      ".o0d.s0a2aAc0a.q0a2aAdFa0a.o0a2bAcFb0a.o0a2bAcFa0b.n0a2bAdFa0b.n0a2bAeFa0a.n0a2bAb2aAb0a.n0a2cAb0c.o0a2bAc0a.q0a2bAb0a.q0a2cAb0a.q0a2cAb0a.p0b2cAc0b.m"
      "0a2fAd0a.l0a2fAe0a.j0a2gAa8aAc0a.j0a2fAb0a2aAb0a.j0a2fAb8a0d.j0a2fAb2a0bFa0a.j0a8a2fAb2a0aFa0a.k0b2fAd0a.j0a2dAa0a2e0a.k0a2cAa0a8a2d0a.l0a2bAa0a.a0f.m"
      "0a2aAb0b2b0aAb0a.l0a2bAa0b2aAd0a.m0c.a0a2dAa0a.z.c" },
    { 24, 31, 0, 0,
      ".z.z.g0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFb0b.o0a2aAcFa0c.n0a2bAcFa0c.n0a2bAdFb0a.n0a2aAb0a2aAb0a.n0a2bAc0c.o0a2bAc0a.q0a2bAb0a.q0a2bAc0a.q0a2bAc0a.p0a2c"
      "Ad0b.m0a2eAa2aAc0a.l0a2cAh0a.j0a2cAa8aAf8aAa0a.i0a2cAa0a2aAe0aAa0a.i0a2cAa8a0f2aAa0a.i0a2cAa2a0bFb0bAb0a.i0a2dAa2a0aFb0aAb0a.k0a2dAe2a0a.m0a2bAa2e0a.n"
      "0a2aAb0eAa0a.m0a2aAa0a.a0a2bAb0a.l0a2aAd.a0a2c0a.l0a2aAd0a.a0c.m0a2e0a.r0e.o" },
    { 24, 31, 0, 0,
      ".z.z.f0d.s0a2aAc0a.q0a2aAbFc0a.o0a2bAaFb0bFa0a.n0a2aAbFa0cFa0a.m0a2bAbFa0cFa0a.m0a2bAcFc0a.n0a2bAa0a2aAb0a.o0a2bAc0b.p0a2bAc0a.q0a2bAc0a.q0a2bAc0a.q0a"
      "2bAc0a.p0a2dAc0b.m0a2eAa2aAc0a.l0a2cAh0a.j0a2cAa8aAf8aAa0a.i0a2cAa0b2aAc0bAa0a.i0a2cAa0hAa0a.i0a2cAa8a0f2aAa0a.i0a2dAa0bFb0bAa0a.k0a2dAa0aFb0a2a0a.l0a"
      "2i0a.l0a2bAa0g.m0a2aAc0b2c0a.m0a2bAb0a.a2d0a.m0a2c0a.a0a2aAb0a.n0c.c0c.z.h" },
    { 24, 31, 0, 0,
      ".z.z.z.f0e.r0a2bAc0a.p0a2bAbFc0a.o0a2bAaFe0a.m0a2bAbFb0bFa0a.m0a2aAa2aAaFa0cFa0a.l0a2bAa0aAb0d.m0a2aAb2a0a2aAb0a.m0a2bAc0d.n0a2bAc0a.p0a2bAc0a.q0a2bAc"
      "0a.p0a2dAc0b.m0a2eAa2aAc0a.l0a2cAh0a.j0a2cAa8aAf8aAa0a.i0a2cAa0b2aAc0bAa0a.i0a2cAa0hAa0a.i0a2cAa8a0f2aAa0a.i0a2dAa0bFb0bAa0a.k0a2aAa2bAa0aFb0a2a0a.l0a"
      "2aAa2g0a.m0a2aAa0g.n0a2aAa2a0a.b0a2aAa0b.k0a2aAc0a.b0a2a0aAb0a.j0a2aAc0a.b0a2bAb0a.k0d.d0a2aAb0a.t0c.h" },
    { 24, 32, 0, 0,
      ".z.z.z.y0d.s0a2cAa0a.q0aFc2bAa0a.o0aFb0bFa2bAa0a.n0aFa0cFa2bAa0a.n0aFa0cFa2bAb0a.n0aFc2cAb0a.o0a8a2b0a2bAa0a.p0c8a2bAb0a.q0a2cAb0a.r0a2bAc0a.q0a2cAb0a"
      ".q0a2cAb0a.o0b2dAc0a.m0a8a2bAa2aAe0a.k0a8a2gAc0a.j0a8a2gAa2aAc0a.i0a8a0a2f0a2aAc0a.i0a8b0fAa2aAc0a.i0a8a2a0bFb0b2bAc0a.j0a8a2a0aFb0a2bAd0a.k0a8a2eAd0a"
      ".m0a2bAe0b.m0a8b0a2a0a2aAb0a.n0a8a2b0b2aAb0a.n0a8a2a0a2b0a2aAb0a.p0a2dAb0a.p0a2aAe0a.f" },
    { 24, 30, 0, 1,
      ".z.z.b0d.s0a2aAc0a.q0aFb2bAb0a.p0cFa2bAb0a.o0cFa2bAb0a.o0cFa2bAc0a.n0aFb2dAb0a.o0a8a2b0a2aAb0a.p0c8a2aAc0a.q0a2bAc0a.r0a2bAb0a.r0a2bAc0a.q0a2bAc0a.o0b"
      "2cAc0a.n0a8a2cAe0a.l0a8a2cAf0a.l0a8a2bAb2aAe0a.j0a8a2d0a2aAe0a.j0f8a2bAd0a.k0aFb0b2cAd0a.k0aFb0a2cAe0a.k0a8a2cAf0a.m0a8a2cAd0b.n0b8a2b0a2aAc0a.o0e2aAb"
      "0a.p0a2a0a2bAa0a.p0a8a2a0a2bAa0a.p0a2bAa0c.h" },
    { 24, 30, 0, 2,
      ".z.z.b0d.s0a2bAb0a.q0aFc2bAa0a.p0aFa0bFa2aAb0a.o0dFa2bAa0a.o0dFa2bAb0a.n0aFc2cAb0a.o0a8a2b0a2aAb0a.p0c8a2bAb0a.q0a2cAb0a.r0a2bAb0a.r0a2bAc0a.q0a2bAc0a"
      ".o0b2cAc0a.n0a2cAf0a.l0a8a2bAg0a.k0a8a2fAe0a.j0a8a2e0a2aAd0a.j0gAa2aAd0a.k0aFb0c2bAd0a.j0bFb0b2cAd0a.j0a8a2fAd0a.l0a8a2cAe0b.m0a8b2bAc0aAb0a.m0c2aAb0a"
      "Ac0a.l0a2b0a2aAb0a2aAa0a.m0a2cAb0a.a0b.n0a2aAd0a.k" },
    { 24, 32, 0, 0,
      ".z.z.z.b0d.s0a2bAb0a.q0aFb2bAb0a.p0cFa2aAc0a.o0cFa2bAb0a.o0cFa2bAc0a.n0aFb2dAb0a.o0a8a2b0a2aAb0a.p0c8a2bAb0a.q0a2cAb0a.r0a2bAb0a.r0a2cAb0a.q0a2cAb0a.o"
      "0b2dAb0a.n0a8a2cAe0a.l0a8a2eAd0a.l0a8a2cAa2aAe0a.j0a8a2d0a2bAd0a.j0fAa2bAd0a.k0aFb0b2cAd0a.k0aFb0a2dAd0a.k0a8a2eAe0a.l0a8a2bAf0a.n0b2cAb0b.p0a8a0a2bAb"
      "0a.q0c2bAb0a.p0a2b0a2aAb0a.o0a2dAc0a.o0a2bAd0a.f" },
    { 24, 29, 0, 2,
      ".e0d.s0a2aAc0a.q0aFa2bAc0a.p0bFa2bAc0a.o0bFa2bAc0a.o0bFa2cAc0a.n0aFa8a2cAc0a.o0a2eAb0a.p0c2bAc0a.q0a2bAc0a.r0a2bAb0a.r0a2bAc0a.q0a2bAc0a.o0b2bAd0b.m0a"
      "8a2bAg0a.k0a8a2dAf0a.k0a8a2bAa2aAg0a.j0a8a2b0a2bAf0a.j0dAa2bAf0a.j0aFa0b2cAf0a.j0aFa0a2cAg0a.j0a8a2cAa2a0a2aAc0a.l0a8a2d0a2bAc0a.l0a8a2d0a2bAb0a.l0f.a"
      "0a2aAb0a.k0a8a2a0aAb0b2bAa0a.l0a2dAa0b2c0a.l0a2cAb0a.a0c.z.f" },
    { 24, 31, 0, 0,
      ".z.z.e0d.s0a2aAc0a.q0aFb2bAb0a.p0cFa2bAb0a.o0cFa2bAb0a.o0cFa2cAb0a.n0aFb2dAb0a.o0a8a2b0a2bAa0a.p0c8a2bAb0a.q0a2cAb0a.r0a2bAb0a.r0a2cAb0a.q0a2cAb0a.o0b"
      "2dAc0a.m0a8a2dAe0a.k0a8a2gAc0a.j0a8b2fAa2aAc0a.i0a8a0a2f0a2aAc0a.i0a8a2a0fAa2aAc0a.i0a8a2a0bFb0b2bAc0a.j0a8a2a0aFb0a2bAd0a.k0a2fAd0a.m0a8b2dAb0a.m0a8a"
      "0e2bAa0a.m0a8a2bAa0a.a0a2aAa0a.m0a8a2b0a.a8a2cAa0a.m0c.a0a2dAa0a.q0a2aAd0a.r0e.d" },
    { 24, 31, 0, 0,
      ".z.z.f0d.s0a2aAc0a.q0aFc2aAb0a.o0aFa0bFb2aAb0a.n0aFa0cFa2aAb0a.n0aFa0cFa2aAc0a.n0aFc2cAb0a.o0a8a2b0a2aAb0a.p0b8a2bAb0a.q0a2cAb0a.q0a2cAb0a.q0a2cAb0a.q"
      "0a2cAb0a.o0b2cAd0a.m0a8a2cAf0a.k0a2hAc0a.j0a8b2f8a2aAc0a.i0a8a0b2d0b2aAc0a.i0a8a0h2aAc0a.i0a8a2a0f8a2aAc0a.j0a2a0bFb0b2aAd0a.k8a2a0aFb0a2aAd0a.m0a8b2e"
      "Ab0a.n0g2aAb0a.m0a2c0b2cAa0a.l0a8a2bAa.a0a2bAb0a.l0a2bAa0a.a0aAc0a.n0c.c0c.z.c" },
    { 24, 31, 0, 0,
      ".z.z.z.a0e.r0a2bAc0a.p0aFc2aAc0a.n0aFe2aAb0a.n0aFa0bFb2aAc0a.m0aFa0cFa2aAa2aAa0a.n0d2aAa0a2aAb0a.n0a8a2b0a8a2bAa0a.o0d2cAb0a.q0a2cAb0a.r0a2cAb0a.q0a2c"
      "Ab0a.o0b2cAd0a.m0a8a2cAf0a.k0a2hAc0a.j0a8b2f8a2aAc0a.i0a8a0b2d0b2aAc0a.i0a8a0h2aAc0a.i0a8a2a0f8a2aAc0a.j0a8a0bFb0b2aAd0a.k0a2a0aFb0a2aAb2aAa0a.m0a8b2f"
      "Aa0a.n0g2aAa0a.l0b2b0a.b0a2bAa0a.k0a8a2a0aAa0a.b0a2aAc0a.j0a2bAb0a.b0a2cAa0a.j0a2bAa0a.d0d.l0c.m" },
    { 24, 30, 0, 2,
      ".i0e.r0a2aFa0bAa0a.p0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aFeAa0a.o0a2aAaFcAb0a.o0a2bAd2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r0a8a2aAc0a.q0a2bAc"
      "0a.q0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe0a.i0a8a2cAj0a.h0a8a2b8aAf8aAc0a.h0a8a2b0a2aAe0aAc0a.h0a8a2b0hAc0a.i0a2b8a0bFb0b8aAb0a.j0a8a2aAa2a0aFb"
      "0bAb2a0a.k0a2cAf2a0a.m0a8a2g0a.n0c2aAa0a2aAa0c.l0a8b0a2aAa0a2aAa0aAb0a.k0a8a2cAa0a2aAd0a.k0a8a2cAa0a2cAb0a.f" },
    { 24, 32, 0, 0,
      ".z.z.e0e.r0aAe0a.p0aAa2aFcAb0a.o0a2aFb0bFaAa0a.o0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aAaFcAa2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r0a8a2aAc0a.q"
      "0a2bAc0a.q0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe0a.i0a8a2cAj0a.h0a8a2b8aAf8aAc0a.h0a8a2b0a2aAe0aAc0a.h0a8a2b0hAc0a.i0a2b8a0bFb0b8aAb0a.j0a8a2aAa"
      "2a0aFb0bAb2a0a.k0a2cAf2a0a.m0a8a2g0a.n0c2aAa0a2aAa0c.l0a8b0a2aAa0a2aAa0aAb0a.k0a8a2cAa0a2aAd0a.k0a8a2cAa0a2cAb0a.f" },
    { 24, 32, 0, 0,
      ".z.z.a0e.r0aAe0a.p0aAa2aFcAb0a.o0a2aFa7a0bFaAa0a.o0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aAe2a0a.p0a2e0a.r0f.s0a2bAb0a.s0a2bAb0a.s0a2aAb0a.s0a2aAc0a.r0a2b"
      "Ac0a.q0a2bAc0a.p0a2bAe0a.m0b2cAa2aAd0a.k0a8a2cAh0a.i0a8a2bAg8aAb0a.i0a8a2a8a2aAd0cAc0a.h0a8a2b0hAc0a.h0a8a2b0hAc0a.i0a2b8a0a4aCb4a0a8aAb0a.j0a8a2aAa4a"
      "CbFa0bAb2a0a.k0a2b4aCaAe2a0a.m0a8a2g0a.n0c2aAa0a2aAa0c.l0a8b0a2aAa0a2aAa0aAb0a.k0a8a2cAa0a2aAd0a.k0a8a2cAa0a2cAb0a.f" },
    { 24, 20, 0, 12,
      ".e0e.r0a2bAc0b.o0a2dAd0b.m0a2b0b2cAc0a.l0a2c0a2bAaFbAb0a.l0a2b0a2aFb0bFaAa0a.l0a2b0a2aFa0cFaAa0a.k0a2bAa0a2aFa0cFa2a0a.k0a2bAa2a0a2aFcAa0a.k0a8a2bAc0e"
      "Aa0a.j0a8a2b8aAi0a.i0a8a2b0a2aAe0aAb0a.j0a2b8a0f8aAb0a.j0a8a2aAa2a0a7aFa0bAb2a0a.k0a2cAf2a0a.m0a8a2g0a.m0m.j0a2aAd0a.b0a2cAa0a.i0a2aAd0a.b0a2cAa0a.i0a"
      "2e0a.n" },
    { 24, 28, 0, 4,
      ".g0e.r0a2aAd0a.p0a2aAaFcAb0a.o0a2aFa0bFbAa0a.o0a2aFa0bFbAb0a.n0a2aFa0bFbAb0a.n0a2aAaFcAa2aAb0a.n0a2e0aAb0a.o0e2bAa0a.s0a2bAb0a.r0a2bAb0a.r0a2aAc0a.q0a"
      "2bAc0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2cAh0a.i0a8a2eAh0a.h0a8a2a8a0a2eAe0a.h0a8a2a0c8a2d8aAc0a.h0a8a2a0iAc0a.i0a2a8a0aFb0d4aCc0a.i0a8a2aAaFb0b4eCb0a.i0a2c"
      "Ae4aCb4aCa0a.g0d8a2g0aCb0a.g0a8b2bAa0d2aAa0d.h0a8a2cAa0a.a0a2bAc0a.q0a2bAc0a.q0a2cAb0a.e" },
    { 32, 24, 0, 1,
      ".n0e.z0aAe0a.x0aAa2aFcAb0a.w0a2aFb0bFaAa0a.w0a2aFa0cFaAa0a.w0a2aFa0cFaAa0a.w0a2aAaFcAa2a0a.x0a2e0a.z0e.z0a2aAd0a.w0b2bAe0a.u0a8a2bAg0a.s0a8a2dAa2aAe0a"
      ".q0a8a2cAj0a.p0a8a2b8aAj0a.p0a8a2bAb0dAe0a.p0a8a2b0hAc0a.q0a2b0hAb0a.p0c8a2aAa0bFb0bAb2a0b.n0aAb0a2bAh2a0aAb0a.l0a2aAc0aAb2eAb0aAd0a.l0a2aAd2a0e2aAe0a"
      ".n0a2d0a.e0a2aAb2a0a.p0d.g0d.i" },
    { 24, 25, 0, 7,
      ".z.h0e.r0aAe0a.p0aAa2aFcAb0a.o0a2aFb0bFaAa0a.o0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aAaFcAa2a0a.p0a2e0a.r0e.r0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe"
      "0a.i0a8a2cAj0a.h0a8a2b8aAj0a.h0a8a2bAb0dAe0a.g0b8a2b0hAc0b.e0aAb0a2b0hAb0aAb0a.c0a2aAb0a8a2aAa0bFb0bAb2a0aAc0a.b0a2aAb0a2bAh2a0aAd0a.b0a2bAb2bAa2eAb2a"
      "Ac2a0a.d0a2d0i2d0a.f0d.i0d.z.b" },
    { 32, 30, -8, 2,
      ".z.z.z.c0d.z.a0a2aAc0a.y0aFb2bAb0a.x0bFb2bAb0a.w0cFa2cAa0a.w0cFa2cAb0a.v0aFb2bAa2aAb0a.w0a8a2b0a2bAa0a.x0c8a2bAb0a.y0a2cAb0a.z0a2bAb0a.z0a2cAb0a.y0a2a"
      "Aa2aAb0a.w0b2cAc0a.v0a8a2bAb2aAc0a.u0d2aAb2aAb0a.u0b4b0a2aAa2aAc0a.u0b4b0a2aAa2aAb0a.u0b4a0b2aAa2aAb0a.v0d2aAd0a.t0fAe0a.s0aFb0cAb2aAb0a.u0a8a2eAb0a.u"
      "0a8b0a8a0a2aAb0a.v0a8a2b0b2aAb0a.v0a8a2a0a2b0a2aAb0a.v0c2dAb0a.x0a2bAd0a.e" },
    { 32, 31, -8, 0,
      ".z.z.z.c0d.z.a0a2aAc0a.y0aFb2bAb0a.x0bFb2bAb0a.w0cFa2cAa0a.w0cFa2cAb0a.v0aFb2bAa2aAb0a.w0a8a2b0a2bAa0a.x0c8a2bAb0a.y0a2cAb0a.z0a2bAb0a.z0a2cAb0a.y0a2a"
      "Aa2aAb0a.w0b2cAc0a.v0a8a2bAb2aAc0a.u0d2aAb2aAb0a.v0a4b0a2aAa2aAc0a.u0b4b0a2aAa2aAb0a.u0b4a0b2aAa2aAb0a.u0e2aAd0a.t0fAe0a.s0aFb0cAb2aAb0a.u0a8a2eAb0b.v"
      "0a8b2eAb0a.u0h2aAb0a.u0a2c0b2cAa0a.t0a8a2bAa.a0a2bAb0a.t0a2bAa0a.a0aAc0a.v0c.c0c.d" },
    { 32, 29, 0, 2,
      ".z.z.z0e.z0aAe0a.x0aAa2aFcAb0a.w0a2aFeAa0a.w0a2aFb0bFaAa0a.w0a2aFa0cFaAa0a.w0a2aAa0cAa2a0a.x0a2e0a.y0f.z0a2cAb0a.w0b2bAe0a.u0a8a2bAg0a.s0a8a2dAa2aAe0a"
      ".q0a8a2c0fAd0a.p0a8a2b0a4b0a4a0a4a0aAc0a.p0a8a2a0a4a0c4a0b4a0aAb0a.p0a8a2a0jAb0a.q0a2b0hAb0a.r0a8a2aAa2a0aFb0bAb2a0a.s0a2cAf2a0a.s0c8a2dAb2a0c.q0a2aAb"
      "0iAb0a.p0a2aAb8a2aAa0a.a0aAe0a.p0a2dAb0a.a0a2aAc2a0a.q0b2c0a.c0a2c0a.t0c.e0c.z.p" },
    { 24, 40, 0, -8,
      ".z.z.z.z.z.z.z.u0e.r0a2aFa0bAa0a.p0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aFeAa0a.o0a2aAaFcAb0a.o0a2bAd2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r0a8a"
      "2aAc0a.q0a2bAc0a.q0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe0a.i0a8a2c0fAd0a.h0a8a2b0a4b0a4a0a4a0aAc0a.h0a8a2a0a4a0c4a0b4a0aAb0a.h0a8a2a0jAb0a.i0a2b"
      "0hAb0a.j0a8a2aAa2a0aFb0bAb2a0a.k0a2cAf2a0a.k0c8a2dAb2a0c.i0a2aAb0a2aAa0b2aAa0bAb0a.h0a2aAb8a2aAa0a.a0aAe0a.h0a2dAb0a.a0a2aAc2a0a.i0b2c0a.c0a2c0a.l0c.e"
      "0c.z.c" },
    { 24, 40, 0, -8,
      ".z.z.z.z.z.z.z.z.z.p0e.r0a2aFa0bAa0a.p0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aFeAa0a.o0a2aAaFcAb0a.o0a2bAd2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r"
      "0a8a2aAc0a.q0a2bAc0a.q0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe0a.i0a8a2c0fAd0a.h0a8a2b0a4b0a4a0a4a0aAc0a.h0a8a2a0a4a0c4a0b4a0aAb0a.h0a8a2a0jAb0a.i"
      "0a2b0hAb0a.j0a8a2aAa2a0aFb0bAb2a0a.k0a2cAf2a0a.m0a8a2g0a.m0c2aAa0c2aAa0a.a0b.i0a8b0a2aAa0a.b0a2aAa0aAb0a.g0a8a2cAa0a.c0a2aAd0a.g0a8a2cAa0a.c0a2cAb0a.c" },
    { 32, 30, 0, 2,
      ".z.z.w0d.z.a0a2aAc0a.y0a2aAcFb0a.w0a2bAbFb0b.w0a2aAcFa0c.v0a2bAcFa0c.v0a2bAdFb0a.v0a2aAb0a2aAb0a.v0a2bAc0c.w0a2bAc0a.y0a2bAb0a.y0a2bAc0a.y0a2dAa0a.y0a"
      "2cAc0b.v0a2cAa2bAc0a.u0a2bAa2bAa0d.t0a2cAa2aAa0a4b0b.t0a2bAa2aAa0a4b0b.u0a2bAa2aAa0b4a0b.u0a2dAa0d.v0a2e0f.u0a2b8a2b0cFb0a.u0a2b8b2d0a.w0a2bAa0a8a0aAb"
      "0a.v0a2bAa0bAc0a.u0a2bAa0aAb0a2aAa0a.u0a2bAd0c.v0a2eAa0a.s" },
    { 32, 31, 0, 0,
      ".z.z.w0d.z.a0a2bAb0a.y0a2bAbFb0a.w0a2bAbFb0b.w0a2aAcFa0c.v0a2bAcFa0c.v0a2bAa2aAbFb0a.v0a2aAb0aAb8a0a.v0a2bAb8a0c.w0a2bAc0a.y0a2bAb0a.y0a2bAc0a.y0a2bAa"
      "2aAa0a.y0a2cAc0b.v0a2cAa2bAb8a0a.u0a2bAa2bAa0d.t0a2cAa2aAa0a4b0a.u0a2bAa2aAa0a4b0b.u0a2bAa2aAa0b4a0b.u0a2dAa0e.u0a2e0f.u0a2bAa2b0cFb0a.t0b2bAf0a.t0a2b"
      "Aa2f0a.t0a2bAa0h.t0a2aAc0bAc0a.u0a2bAb0a.a2aAc0a.u0a2c0a.a0a2aAb0a.v0c.c0c.s" },
    { 24, 31, 0, 0,
      ".z.z.l0d.s0a2aAc0a.q0a2aAcFb0a.p0a2aAbFb0b.o0a2aAcFa0c.n0a2bAcFa0c.m0a2bAeFb0a.m0a2bAb0a2aAb0a.n0a2aAc0d.n0a2bAc0a.q0a2bAb0a.q0a2bAc0a.p0a2cAc.p0a2dAc"
      ".o0a2dAd.n0a2eAd.n0a2dAa8aAc.m0a2dAa0a2d.m0a2cAb8a0d.m0a2cAb2a0bFb.m0a2cAc2a0aFb.d0a.i0a2cAe0eAa0a.i0a2cAd0bAb0aAa0a.j0a2cAb2a0a2aAb0aAa0a.k0b2cAa2bAb"
      "0b.n0c2aAd0a.r0a2c0a.t0c.z.e" },
    { 24, 27, 0, 0,
      ".z.h0d.s0a2aAc0a.q0a2aAcFb0a.p0a2aAbFb0b.o0a2aAcFa0c.o0a2aAcFa0c.o0a2aAa2aAbFb0a.o0a2aAa2bAb0a.p0a2aAb0c.q0a2bAb0a.q0a2bAc0a.q0a2bAc0a.p0a2dAc0b.n0a2d"
      "Ae.n0a2cAb8aAc.m0a2dAa0a2d.d0a.h0a2cAb8a0f.a0aAa0a.g0a2cAb2a0bFa0aAb0bAa0a.g0a2cAc2a0aFa2aAb0bAa0a.h0a2cAc0b2aAb0a.a0a.j0a2cAf2a0a.m0b2bAb2c0a.p0b2c0b"
      ".s0c.z.z.f" },
    { 24, 31, 0, 0,
      ".z.z.z.l0d.r0b2bAb0a.o0b2cAbFb0a.m0a2cAcFb0b.l0a2bAeFa0c.k0a2bAd2aAaFa0c.j0a2bAd2bAbFb0a.i0a2cAc0c2aAb0a.j0a2cAb0a.c0c.j0a2cAb0a.p0a2dAb0a.o0a2eAc.n0a"
      "2eAd.n0a2eAd.n0a2dAa8aAc.m0a2dAa0a2d.m0a2cAb8a0d.m0a2cAb2a0bFb.m0a2cAc2a0aFb.n0a2cAe2a.o0a2cAc0c.o0b2cAa0aAb0a.p0a2bAd0a.p0a2eAa0a.q0a2c0b.s0c.z.z.f" },
    { 24, 27, 0, 0,
      ".z.k0d.s0a2aAc0a.q0a2aAcFb0a.p0a2aAbFb0b.o0a2aAcFa0c.o0a2aAcFa0c.o0a2aAa2aAbFb0a.o0a2aAa2bAb0a.p0a2aAb0c.q0a2bAb0a.q0a2bAc0a.p0b2bAc0a.o0a2eAc.o0a2eAc"
      ".n0a2eAb8aAa.n0a2eAb0a2a.n0a2dAc8a0a.b0b.j0a2dAc2a0cAb0a.i0a2dAd2a0a2aAb0a.j0a2dAd0a2aAb0a.k0b2dAe2a0a.m0c2bAb2c0a.p0b2c0b.s0c.z.z.b" },
    { 24, 26, 0, 0,
      ".h0e.r0aAe0a.p0aAa2aFcAb0a.o0a2aFb0bFaAa0a.o0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aAaFcAa2a0a.p0a2e0a.r0b2a0b.u0a2aAa.u0a2b.v0a2a.e0a.o0b2a.eAa0a.m0a2bAa"
      ".eAb0a.l0a2bAa.eAb0a.k0a2b0a2a.eAb0a.k0a2b0b.e0aAa0a.k0a2b0b.eAb0a.l0a2c.eAb0a.l0c2a.eAa0b.l0aAb0a.e0aAb0a.j0a2bAb0a.c0aAd0a.i0a2cAb0a.a0a2cAb0a.j0a2b"
      "Ab0a.a0a2cAb0a.k0a2aAb0a.a0a2bAb0a.m0c.c0d.c" },
    { 24, 27, 8, 0,
      ".j0b.vAb0a.uAc0a.t2bAa0a.t2bAa0a.t2bAb0a.s2cAa0a.s0b2aAa0a.s0a2bAb0a.r0a2bAb0a.r0a2cAa0a.q0a2dAa0a.q0a2cAc0a.o0a2dAc0a.j0a.b0b2eAc0a.i0a2a0b2fAd0a.h0a"
      "2b0a2gAd0a.h0a2b0a2eAf0a.h0a2fAh0a.h0a2dAj0a.i0a2dAh0a.k0b2bAg0a.n0a2eAb0a.p0g.z.z.z.e" },
    { 24, 27, 0, 0,
      ".i0e.r0aAe0a.p0aAa2aAe0a.o0a2aAf0a.o0a2aAf0a.o0a2bAe0a.o0a2eAa2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r0a8a2aAc0a.q0a2bAc0a.q0a2aAd0a.o0b2bAe0a"
      ".m0a8a2bAg0a.k0a8a2cAh0a.i0a8a2cAj0a.h0a8a2cAj0a.h0a8a2cAj0a.h0a8a2cAj0a.i0a2dAh0a.j0a8a2dAf2a0a.k0a2fAc2a0a.m0a8a2g0a.o0h.i" },
    { 24, 31, 8, 0,
      ".z.z0d.s0a2cAa0a.q0aFb2cAa0a.p0bFb2bAa0a.p0cFa2cAa0a.o0cFa2cAb0a.n0aFb2eAb0a.n0a2c0a2bAb0a.o0d2cAa0a.r0a2cAb0a.r0a2bAb0a.r0a2cAb0a.r2cAc0a.q2cAd0a.p2d"
      "Ad0a.o2dAe0a.n2c8a2aAd0a.n2d0a2aAd0a.m0d8a2bAc0a.mFb0b2cAc0a.h0a.dFb0a2dAc0a.g0a2a0e2eAc0a.h0a2a0a2aAa0b2dAc0a.i0a2a0a2aAb0a2cAc0a.k0b2aAc2bAb0b.m0a2b"
      "Aa2b0c.p0a2c0a.t0c.z.l" },
    { 24, 28, 8, 0,
      ".z.h0d.s0a2cAa0a.q0aFb2cAa0a.p0bFb2bAa0a.p0cFa2cAa0a.o0cFa2cAa0a.o0aFb2bAa2aAa0a.p0a2bAb2aAa0a.q0c2bAa0a.r0a2bAb0a.r0a2cAb0a.q0a2cAb0a.o0b2cAd0a.n2eAd"
      "0a.n2c8a2bAc0a.i0a.d2d0a2aAd0a.g0a2a0a.a0f8a2bAc0a.g0a2a0b2aAa0aFa0b2cAc0a.g0a2a0b2aAbFa0a2dAc0a.h0a.a0a2aAb0b2cAc0a.k0a2bAb2cAc0a.m0a2eAb0b.o0b2c0b.s"
      "0c.z.z.z.e" },
    { 24, 31, 8, 0,
      ".z.z.v0d.s0a2bAb0b.p0aFb2bAc0b.n0bFb2cAc0a.m0cFa2eAb0a.l0cFa2aAa2dAb0a.k0aFb2bAa2eAb0a.k0a2bAa0c2cAc0a.k0c.c0a2bAc0a.r0a2bAc0a.q0a2bAd0a.p2cAe0a.o2dAe"
      "0a.n2dAe0a.n2c8aAe0a.n2d0a2aAd0a.m0d8a2bAc0a.mFb0b2cAc0a.mFb0a2dAc0a.m2fAc0a.m0c2cAc0a.m0aAb0a2cAa0b.n0aAc2c0a.p0a2aAc2b0a.q0b2c0a.t0c.z.z.g" },
    { 24, 37, 8, -7,
      ".z.z.z.z.z.z.z.z.w0c.s0b2aAb0a.q0cFa2aAb0a.p0cFa2aAc0a.o0aFc2aAc0a.o0aFb2bAa2aAa0a.o0a2fAa0a.p0a2aAb0aAb0a.q0b2bAb0a.p0b2bAb0a.p0a2cAc0a.n0b2cAc0a.m0b"
      "Ac2aAd0a.l0a2cAf0a.m2bAb2aAe0a.m0b2aAb2aAc0a.n4b0a2aAa2aAc0a.n0a4b0a2aAa2aAc0a.m0a4a0b2aAa2aAc0a.m0d2aAe0a.h0a.c0eAf0a.g0a2a0cFb0bAb2aAc0a.h0a2a0a2aAa"
      "0a8a2dAc0a.i0a2a0a2aAb0a2cAc0a.k0b2aAc2bAb0b.m0a2bAa2b0c.p0a2c0a.t0c.p" },
    { 24, 37, 0, -7,
      ".z.z.z.z.z.z.z.z.n0c.t0a2bAa0b.q0a2bAaFa0c.o0a2cAaFa0c.o0a2cAaFc0a.o0a2aAa2aAbFb0a.o0a2aAf0a.o0a2b0a2bAa0a.p0a2bAb0b.r0a2bAb0b.q0a2cAc0a.q0a2cAc0b.o0a"
      "2dAa2c0b.n0a2fAc0a.m0a2eAa2bAb.n0a2cAa2bAa0b.n0a2cAa2aAa0a4b.m0a2cAa2aAa0a4b0a.m0a2cAa2aAa0b4a0a.m0a2eAa0d.m0a2f0e.c0a.i0a2cAa2b0bFb0cAa0a.i0a2cAd8a0a"
      "Ab0aAa0a.j0a2dAb0a2aAb0aAa0a.k0b2eAc0b.n0c2cAb0a.r0a2c0a.t0c.e" },
    { 24, 32, 0, 3,
      ".z.z.z.z.r0e.r0aAe0a.p0aAg0a.o0aAa2aFcAb0a.o0a2aFeAa0a.o0a2aFb0bFaAa0a.o0a2aFa0cFa2a0a.p0aAa0cAa0aAa0a.p0eAb0b.p0a2cAd0a.p0a2dAc0a.o0a2bAf0a.n0a2aAb2a"
      "0e.n0a2aAa2a0a4d0a.m0a2aAa2a0a4a0b4a0a4a.m0a2aAa2a0d4a0b.m0a2aAa2a0g.m0a2aAa2a0g.d0a.i0a2aAa2a0bFb0b.a0cAa0a.i0a2bAe8a0aAb0aAa0a.j0a2cAc0a2aAb0aAa0a.k"
      "0b2eAc0b.n0c2cAb0a.r0a2c0a.t0c.z.z.d" },
    { 24, 30, 8, 4,
      ".z.z.z.z.i0e.r0a2aAd0a.p0a2dAc0a.o0a2bFcAb0a.o0a2aFeAa0a.o0a2aFa0bFbAa0a.o0a2aFa0cFaAa0a.n0a2a0a2a0c2a0a.n0b2b0e.n0a2dAc0a.n0a2cAd0a.n0a2eAc0a.n0eAa2a"
      "Ab0a.n0a4d0aAa2aAa0a.n4a0a4a0b4a0aAc0a.m0b4a0dAa2aAa0a.m0gAa2aAa0a.h0a.d0gAa2aAa0a.g0a2a0c.a0bFb0bAa2aAa0a.h0a2a0a2aAa0a8a2dAc0a.i0a2a0a2aAb0a2bAd0a.k"
      "0b2aAg0b.m0a2bAb2a0c.p0a2c0a.t0c.z.k" },
    { 32, 29, -8, 1,
      ".z.v0d.z.a0a2cAa0a.y0aFb2cAa0a.x0bFb2bAa0a.x0cFa2cAa0a.w0cFa2cAb0a.v0aFb2eAb0a.v0a2c0a2bAb0a.w0d2cAa0a.z0a2cAb0a.z.a2bAb0a.z.a2cAb0a.z2cAc0a.y0a2cAc0a"
      ".x2bAb2aAc0a.w0b2aAb2aAc0a.v4b0a2aAa2aAc0a.v0a4b0a2aAa2aAc0a.u0a4a0b2aAa2aAc0a.u0d2aAe0a.q0a.b0eAf0a.p0a2a0bFb0bAb2aAc0a.q0a2a0a2aAa0a8a2cAc0a.r0a2a0a"
      "2aAb0a2bAc0a.t0b2aAc2aAb0b.v0a2bAa2b0b.y0a2c.z.c0b.j" },
    { 32, 31, 0, 0,
      ".z.z.z.z.h0d.z.a0a2aAc0a.y0a2aAcFb0a.x0a2aAbFb0b.w0a2aAcFa0c.v0a2bAcFa0c.u0a2bAeFb0a.u0a2bAb0aAc0a.v0a2aAc0d.v0a2bAc0a.y0a2bAb.z0a2bAc.y0a2cAc.x0a2cAc"
      "0a.w0a2cAa2bAb.v0a2cAa2bAa0b.v0a2cAa2aAa0a4b.u0a2cAa2aAa0a4b0a.u0a2cAa2aAa0b4a0a.u0a2eAa0d.u0a2f0e.c0a.q0a2f0bFb0cAa0a.q0a2cAd8a0a2aAa0aAa0a.r0a2cAc0a"
      "2bAa0aAa0a.s0b2bAb2cAa0b.v0cAb2aAb0a.z0aAc0a.z.b0c.o" },
    { 24, 32, 0, 0,
      ".z.i0e.r0aAe0a.p0aAa2aAe0a.o0a2aAf0a.o0a2aAf0a.o0a2bAe0a.o0a2eAa2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.s0a2aAc0a.r0a2aAc0a.r0a2aAd0a.o0b2bAe0a"
      ".m0a8a2bAg0a.k0a8a2cAh0a.i0a8a2cAj0a.h0a8a2cAj0a.h0a8a2cAj0a.h0a8a2cAj0a.i0a2dAh0a.j0a8a2dAf2a0a.k0a2fAc2a0a.m0a8a2g0b.n0b2aAa0a2aAa0aAb0a.l0c2aAa0a2b"
      "0a2aAa0a.k0a2dAa0b2d0a.k0a2e0a.q0a2a8d0a.i" },
    { 24, 32, 0, 0,
      ".z.k0e.r0aAe0a.p0aAa2bAa2aAb0a.o0a2bAa2aAc0a.o0a2aAa2aAa2aAb0a.o0a2bAa2aAa2aAa0a.o0a8a2dAa2a0a.p0a8a2a8a2b0a.r0e.s0a2aAb0a.s0a2bAa0a.r0a8a2aAb0a.r0a2a"
      "Aa2aAa0a.q0a8a2bAb0a.q0a8a2aAc0a.o0b8a2aAa2aAb2a0a.m0a8a2bAa2aAd2a0a.k0a8a2dAf2a0a.i0a8a2a8a2bAa2aAf2a0a.h0a8b2bAa2aAh0a.h0a8a2dAh2a0a.h0a8b2bAa2aAh0a"
      ".i0a2a8a2bAa2aAa2aAc2a0a.j0a8a2dAa2aAa2aAa2b0a.k0a8a2a8a2dAa2b0a.m0b2a8a2a8a2c0a.m0a8b0a2b0a2aAa0a.n0a8a2a0a2b0a2aAa0c.l0a2d0b2bAc0a.q0a2dAa0a.q0a8d2a"
      "0a.c" },
    { 24, 32, 0, 0,
      ".z.i2aAa2aAa2a.r2eAa2a.p0a8a2cAa2aAa0a.o0a2a8a2cAa2a0a.o0a8a2f0a.o0a8b2a8a2c0a.o0b8b2a8a2a0b.p0g.r0a8a2b0a.s0a2bAa0a.s0a8a2b0a.s0a2bAb.s0a8a2bAa0a.r0a"
      "2bAa2b.r8b2bAa2b.o8c2dAa2b.m8c2bAa2aAa2aAa2b.k8c2a8a2bAa2aAa2aAa2b.i0a8b2a8a2bAa2aAa2aAa2aAa2a0a.h0a8c2dAa2aAa2aAa2b0a.h0a8b2a8a2bAa2aAa2aAa2aAa2a0a.h"
      "0b2a8a2a8a2bAa2aAa2aAa2a0b.i0a8a2a8a2dAa2aAa2b0a.j0b8a2a8a2g0b.k0b8a2a8a2a8a2c0b.m0c8b0a8a2a0a2b.n0b8a2a0a8a2a0a2b0a.l8b2a8a2a0b8a2a8a2a0a.k0a8a2a8a2a"
      "8a0g.k0a8e0a.q0g.i" },
    { 24, 32, 0, 0,
      ".z.k0e.r0a2a8a2c0a.p0a8b2e0a.o0a8c2a8a2b0a.o0a8b2a8a2a8a2a0a.o0a8c2a8a2b0a.o0a8d2a8a2a0a.p0a8e0a.r0e.s0a8b2a0a.s0a8a2b0a.r0a8c2a0a.r0a8b2b0a.q0a8b2a8a"
      "2a0a.q0a8c2a8a0a.o0b8c2a8a2a8a0a.m0a8d2a8a2a8a2a8a0a.k0a8d2a8a2e8a0a.i0a8d2a8a2g8a0a.h0a8c2a8a2h8a0a.h0a8d2a8a2g8a0a.h0a8c2a8a2g8b0a.i0a8c2a8a2e8a2a0a"
      ".j0a8d2a8a2a8a2a8a2a8a0a.k0a8d2a8a2a8a2a8a0a.m0b8e2a8a0a.m0a8b0a8b0a2b0c.l0a8b0a8b0a8a2a8c0a.k0a8d0b2a8a2a8a2a0a.q0a8e0a.z.a" },
    { 24, 32, 0, 0,
      ".z.z.g0e.r0a8e0a.p0a8g0a.o0a8g0a.o0a8g0a.o0a8g0a.o0a8a0a8e0a.p0a8a0a8c0a.r0e.s0a8c0a.s0a8c0a.s0a8c0a.s0b8c0a.r0a8d0a.r0b8d0a.o0c8f0a.m0a8a0a8a0a8f0a.k"
      "0a8a0a8e2a8d0a.i0a8a0a8g2a8d0a.h0b8g2a8a2a8c0a.h0a8a0a8e2a8a2a8d0a.h0b8g2a8a2a8c0a.i0b8e2a8a2a8c0a.j0a8a0a8j0a.k0a8j0a.m0a8h0b.m0c2a8a0a8b0a8b0a.k0a8b"
      "2a8b0a8b0a8a0b.k0a8a2a8a2a8a0b8b0a8a0a.k0a8e0a.i" },
    { 16, 37, 0, 0,
      ".a0aFa0cFa0a.i0aFb0bFaAa0a.h0aAaFcAb0a.h0aAf0a.h0a2aAc2aAa0a.i0a2cAb0a.j0b2bAb0a.k0a2aAb0a.k0a2aAb0a.k0a2aAb0a.k0a2aAc0a.j0a2aAc0a.j0a2aAd0a.i0a2aAd0a"
      ".i0a2aAe0a.h2bAe0a.h2cAe0a.g2dAd0a.g2dAe0a.f2a0a2bAe0a.f0a2cAe0a.f0a2cAe0a.f2dAe0a.f2cAe0a.g2bAb2aAb0b.g0a2c0a2aAc0a.g0eAc0a.h0a2a0a2aAb0a.h0a2b0a2bAa"
      "0a.h0a2c0c.j0c.z.z.z.x" },
    { 16, 37, 0, 0,
      ".i0aFa0cFa0a.h0aAaFa0bFb0a.h0a2aAaFcAa0a.h0a2aAe0a.h0a2bAc2a0a.h0a2e0a.h0a2bAa2a0b.i0a2bAa0a.k0a2bAa0a.k0a2bAa0a.j0a2cAa0a.j0a2cAa0a.i0a2dAa0a.i0a2dAa"
      "0a.h0a2eAa0a.h0a2eAb.g0a2eAc.g0a2dAd.f0a2eAa2bAa.f0a2eAa2a0a2a.f0a2eAa2b0a.f0a2eAb2a0a.f0a2eAb2b.g0a2eAc.g0b2eAb.f0a2d0a2c0a.f0a2c0e.h0a2bAa0a2a0a.i0a"
      "2aAb0a2aAa0a.i0c2aAb0a.l0c.z.z.z.x" },
    { 24, 18, 0, 0,
      ".d0d.s0aAd0a.q0aFcAc0b.n0aFa0bFbAd0b.l0aFa0cFaAa2aAd0b.j0aFa0cFaAa2bAe0d.g0aFc2a0b2cAg0a.g0d.b0b2cAf0a.n0a2bAf0a.m0a2bAb2bAd0a.k0a2bAa2b0cAc0a.k0a2c0e"
      "2aAa0a.m0a2a0cFa0a2cAa0a.m0a2a0aFb2a0b2aAa0a.n0a2c0bAc0a.m0a2bAa0a.a0aAc0a.n0a2bAb0d.p0d.g" },
    { 24, 16, 0, 0,
      ".z.z.c0f.q0a2b0aAc0a.o0a2b0aAe0a.m0a2b0a2aAc2aAb0a.k0a2c0a2bAb0aAb0a.k0a2c0a2bAc0aAa0a.j0a2b0gAa0aAb0a.i0a2a0c2bAb0aAa0aAb0a.i0a2b0aFc2aAb0bAb0a.i0a2a"
      "0aFa0bFb2aAa0aAb0a.k0bFa0cFa2aAa0aAb0b.j0bFa0cFa2aAa0aAa0bAa0a.h0a2b0aFc2aAa0cAc0a.i0h.b0d.g" },
    { 24, 21, 0, 3,
      ".z.n0d.s0a2bAb0a.p0bFc2aAb0a.n0a2aFa0bFb2aAa0a.m0a2a0aFa0cFa2aAa0a.l0a2b0aFa0cFaAb0a.l0a2aAb0aFc2aAa0a.k0b2bAc0a2aAb0a.k0a2aAa2bAc0d.k0a2fAa0a.n0a2cAa"
      "2cAb0b.k0a2dAa2aAc2aAb0a.j0a2eAb2bAc2a0a.i0a2b0a2aAi0a.i0a2b0cAh0a.i0a2b0bFa0bAe0a.k0a2cFb0cAb2a0a.k0b2cAa2aAb0c.k0a2b0gAb0a.k0a2e0a2aAd0a.g" },
    { 16, 27, 0, 5,
      ".f0e.j0aAe0a.h0aAa2aFcAb0a.g0a2aFb0bFaAa0a.g0a2aFa0cFaAa0a.g0a2aFa0cFaAa0a.g0a2aAaFcAa2a0a.h0a2e0a.j0e.k0a2aAb0a.k0a2aAb0a.k0a2aAb0a.j0a8a2aAc0a.i0a2b"
      "Ac0a.i0a2aAd0a.g0b2bAe0a.e0a8a2bAg0a.c0a8a2dAa2aAe0a.a0a8a2b8aAf8aAc0b8a2b0a2aAe0aAc0b8a2b0hAc0a.a0a2b8a0bFb0b8aAb0a.b0a8a2aAa2a0aFb0bAb2a0a.c0a2cAf2a"
      "0a.e0a8a2g0b.d0a8a2cAa0a2aAd0a.c0a8a2cAa0a2cAb0a.a" },
    { 24, 18, 0, 6,
      ".p0d.s0a2aAc0a.p0b2aAbFc0a.m0b2bAbFb0bFa0a.j0b8a2cAbFa0cFa0a.f0d8a2dAa2aAaFa0cFa0a.e0a8a2fAc0bAaFc0a.e0a8a2eAc0b.b0d.f0a8a2cAd0a.m0a8a2cAf0a.l0a8a2b0c"
      "2aAd0a.l0a2b0e2aAb0a.k0a2bAa2a0aFa0cAa0a.l0a2aAa0b2aFb0a2a0a.m0a2aAb0b2aAb0a.n0a2bAa0a.a0a2aAb0a.n0d2bAb0a.s0d.m" },
    { 24, 16, 0, 0,
      ".z.z.g0f.q0aAc0aAb0a.o0aAb2aAb0aAb0a.m0a8a2cAc0aAb0a.l0a2b0a2aAc0aAc0a.k0a2a0a2bAc0aAc0a.j0a8a2a0a2a0gAb0a.i0a2b0a2a0a2aAc0cAa0a.i0a2b0b2aAbFc0aAb0a.j"
      "0a2b0aAbFb0bFa0aAa0a.i0b8a2a0aAbFa0cFa0b.i0a8a0b8a0a2aAaFa0cFa0b.i0a8a2b0dAaFc0aAb0a.i0d.b0h.c" },
    { 24, 21, 0, 3,
      ".z.b0d.s0a2aAc0a.q0a2aAbFc0b.o0aAbFb0bFaAa0a.n0aAbFa0cFa0aAa0a.m0a2aAaFa0cFa0aAb0a.m0aAbFc0aAa2aAa0a.n0a2aAb0a2cAb0b.m0d2cAb2aAa0a.p0a2aAf0a.m0b2bAc2a"
      "Ac0a.k0a2b8a2cAa2aAd0a.i0a8a2c8b2a8aAe0a.i0a2iAa0aAb0a.i0a2h0cAb0a.j0a2e0bFa0bAb0a.j0a8a2b0cFbAb2a0a.l0c2g0b.l0a8a2a0gAb0a.k0a8a2cAa0a2cAb0a.d" },
    { 16, 27, 0, 5,
      ".f0e.j0aAe0a.h0aAa2aFcAb0a.g0a2aFb0bFaAa0a.g0a2aFa0cFaAa0a.g0a2aFa0cFaAa0a.g0a2aAaFcAa2a0a.h0a2e0a.j0e.k0a2aAb0a.k0a2aAb0a.k0a2aAb0a.j0a8a2aAc0a.i0a2b"
      "Ac0a.i0a2aAd0a.g0b2bAe0a.e0a8a2bAg0a.c0a8a2dAa2aAe0a.a0a8a2b8aAf8aAc0b8a2b0a2aAe0aAc0b8a2b0hAc0a.a0a2b8a0bFb0b8aAb0a.b0a8a2aAa2a0aFb0bAb2a0a.c0a2cAf2a"
      "0a.e0a8a2g0b.d0a8a2cAa0a2aAd0a.c0a8a2cAa0a2cAb0a.a" },
    { 24, 29, 0, 3,
      ".r0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFb0b.o0a2aAcFa0c.n0a2bAcFa0c.m0a2cAa2aAbFb0a.l0a2cAb0a2aAb0a.m0a2bAb0e.m0a2bAb0b8b7a0a.l0a2bAc0a.a0a7a0a.m0a2aAb2b0a"
      ".a0a7a0a.l0a2cAd0b7a0a.k0a8a2dAd0a7a0a.k0a2dAa8aAd7a0a.k0a2dAa0a2aAc7a0a.k0a2cAb8a0d7a0a.k0a2cAb2a0bFb7a0a.k0a8a2cAb2a0aFb7a0a.l0a2dAe7a0a.m0a8a2cAb2a"
      "0a7a0a.n0b2c0c7a0a.o0a2bAa0aAc0a.o0a2bAe0a.p0a2eAa0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".r0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFb0b.n0a2bAcFa0c.m0a2cAcFa0c.l0a2cAb2aAbFb0a.k0a2bAc0a8a2aAb0a.k0a2bAc0a.a0a7a0b.k0a2bAb2a0a.b0a7a0a.l0a2aAb2a0b.b0a"
      "7a0a.k0a8a2bAd0a.a0a7a0a.k0a2dAd0b7a0a.j0a8a2cAa8aAd0a7a0a.j0a2dAa0a2aAc0a7a0a.j0a2cAb8a0e7a0a.j0a2cAb2a0bFb0a7a0a.j0a8a2cAb2a0aFb0a7a0a.k0a2dAe0a7a0a"
      ".l0a8a2cAb2a0b7a0a.m0b2cAa0aAc0a.o0a2bAe0a.p0a2eAa0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".b0d.s0a2bAb0a.q0aFb2bAb0a.p0bFb2aAc0a.o0cFa2aAa2aAa0a.o0cFa2cAb0a.n0aFb2bAa2aAc0a.n0a8a2b0a2bAc0a.n0e2bAb0a.n0a7a8b0b2bAb0a.n0a7a0a.a0a2bAc0a.m0a7a0a"
      ".a0a2cAb0a.m0a7a0b2cAd0a.l0a7a0a8a2bAf0a.k0a7a8a2c8a2aAd0a.k0a7a8a2c0a2bAc0a.k0a7a0d8a2bAc0a.k0a7aFb0b2cAc0a.k0a7aFb0a2dAc0a.k0a7a8a2eAc0a.l0a7a0a8a2c"
      "Ac0a.m0a7a0c2aAb0b.n0a8b2a0a2aAb0a.o0a8a2eAa0a.o0a8a2e0a.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".b0d.s0a2bAb0b.p0aFb2bAc0a.o0bFb2aAd0a.n0cFa2aAa2aAb0a.n0cFa2dAb0a.m0aFb2bAa2bAc0a.m0a8a2aAa8a0a2bAc0a.m0b7a0a.a0a2bAc0a.m0a7a0a.b0a2bAc0a.l0a7a0a.b0b"
      "2bAb0a.l0a7a0a.a0a2dAc0a.k0a7a0b8a2cAd0a.k0a7a0a8a2c8aAe0a.j0a7a0a8a2c0a2aAd0a.j0a7a0e8a2aAd0a.j0a7a0aFb0b2bAd0a.j0a7a0aFb0a2bAe0a.j0a7a0a8a2dAd0a.k0a"
      "7a0b8a2bAd0a.l0a8b2a0a2aAc0b.m0a8a2dAb0a.o0a8a2e0a.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".z.z.z.z.z.h0d.s0bFbAa0a.q0bFbAb0a.p0aFcAd0a.o0a2aAf0a.p0aAe2a0a.o0a2bAc2a0a.o0a2aAd2a0a.h0h2aAd0b.h0a8b2c8a0aAe0a.i0a8a2dAh0a.i0a8a2cAh0a.j0bAa2bAh0a"
      ".i0d2cAf0a.i0bFb0cAg0a.i0a8a2aFa0cAf2a0a.i0a8a2fAe0a.j0a8a2cAa2aAe2a0a.k0a8a2cAd2c0a.j0c8a2h0a.j0a8b0c2aAb2b0b.k0a8a2b0b2aAb0b.m0a8a2a0a2b0a2aAb0a.p0a"
      "2dAb0a.p0a2aAe0a.l" },
    { 24, 30, 0, 2,
      ".i0d.s0a2bAb0a.q0aFb2bAb0a.p0cFa2aAc0a.o0cFa2bAb0a.o0cFa2bAc0a.n0aFb2dAb0a.o0a8a2b0a2aAb0a.p0c2bAb0a.r0a2bAb0a.r0a2bAb0a.q0a2bAc0a.q0a2bAc0a.p0a2cAc0a"
      ".n0b2cAe0a.l0a8a2bAg0a.k0a8a2bAh0a.j0a8a2dAg0a.j0c2dAf0a.j0f2aAe2a0a.i0bFb0c2aAe0a.j0a8a2aFa0c2aAd2a0a.j0a8a2fAb2c0a.k0a8a2dAb2c0a.l0b8b2e0b.l0a8b0c2a"
      "Ab0a.n0a8a2b0b2aAb0a.n0a8a2a0a2b0a2aAb0a.p0a2dAb0a.p0a2aAe0a.j" },
    { 32, 28, -8, 4,
      ".z.i0d.z.a0a2aAc0a.zFb2bAb0a.y0bFa2bAb0a.x0bFa2bAb0a.x0bFa2cAb0a.xFb2cAc0a.w0a8a2a0a2bAc0a.w0b.a0a2bAc0a.z0a2bAc0a.y0a8a2bAc0a.y0a8a2bAc0b.w0a8a2bAe0b"
      ".u0a8b2bAf0a.t0a8a2cAc2aAc0a.r0a8b2bAb2dAc0a.q0a8a2f0a2bAc0a.r0g2cAc0a.r0g2cAc0a.r0a8a0aFb0a2cAd0a.s0a8a2eAd0a.u0a8b2dAb0a.w0e2bAb0a.v0a8a2b0b2aAb0a.v"
      "0a8a2a0a2b0a2aAb0a.x0a2dAb0a.x0a2aAd0a.j" },
    { 24, 30, 0, 2,
      ".z.z.z.z.r0d.s0a2aFb0b.r0aAbFb0b.p0a2aAcFc0a.o0a2aAf0a.o0a2bAd0a.q0a2bAd0a.q0a2cAc0a.q0b2bAc0h.k0a2aAd0a2aAe0a.j0a2bAk0a.j0a2aAk0a.j0a2bAi0b.k0a2cAe2a"
      "0d.j0a2bAd8a0cFb0b.i0a2bAd2a0cFa2aAa0a.j0a2bAe2bAc0a.j0a2bAj0a.j0a2dAf2a0a.l0a2dAc2b0c.l0b2cAb0cAb0a.m0bAc0b2bAa0a.m0a2bAa0aAb0a2aAa0a.m0a2bAd0a.p0a2e"
      "Aa0a.d" },
    { 24, 30, 0, 2,
      ".k0d.s0a2aAc0a.q0a2aAcFb0a.o0a2bAbFa0c.o0a2aAcFa0c.n0a2bAcFa0c.n0a2bAdFb0a.n0a2aAb0a2aAb0a.o0a2aAc0c.p0a2aAc0a.r0a2aAc0a.r0a2aAd0a.q0a2aAd0a.q0a2aAe0a"
      ".o0a2bAe2a0b.m0a2cAg0a.l0a2cAh0a.k0a2bAj0a.j0a2bAg2a0c.j0a2cAc8a0f.k0a2bAc2a0cFb0b.j0a2cAc0cFa2aAa0a.j0a2cAi0a.k0a2cAf2a0a.m0b2cAa2c0b.o0a2bAa0cAb0a.n"
      "0a2aAb0b2bAa0a.m0a2bAa0aAb0a2aAa0a.m0a2bAd0a.p0a2eAa0a.f" },
    { 32, 28, 0, 5,
      ".z.z.e0d.z.a0a2bAb0a.y0a2bAbFb.x0a2bAbFa0b.x0a2aAcFa0b.w0a2bAcFa0b.v0a2bAdFb.v0a2bAc0aAa2a0a.u0a2bAc0a.a0b.u0a2bAc0a.x0a2bAd0a.v0b2bAd0a.u0b2cAe0a.t0a"
      "2cAg0a.s0a2cAh0a.r0a2cAj0a.q0a2cAb0a2aAe2a0a.q0a2bAc2a0g.r0a2bAd0g.r0a2bAd2a0aFb0aAa0a.s0a2bAh0a.u0a2aAb2e0a.u0a2bAb0e.v0a2aAb0b2bAa0a.u0a2bAa0aAb0a2a"
      "Aa0a.u0a2bAd0a.y0a2bAc0a.o" },
    { 24, 32, 0, 0,
      ".z.z.z.z.z.z.g0c.s0bFbAa0a.q0bFbAb0a.p0aFcAd0a.o0a2aAf0a.p0aAe2a0a.o0a2bAc2a0a.o0a2aAd2a0a.h0h2aAd0b.h0a8b2c8a0aAe0a.i0a8a2dAh0a.i0a8a2cAh0a.j0bAa2bAh"
      "0a.i0d2cAf0a.j0aFb0cAg0a.i0a8a2aFa0cAf2a0a.i0a8a2fAe0a.j0a8a2cAa2aAe2a0a.k0a8a2dAc2c0a.j0c8a2a0aAb0a2c0a.j0a2bAa0b2aAb0a2a0b.k0a2bAa0a2bAa0c.n0d2aAc0a"
      ".r0a2cAa0a.s0d.z.l" },
    { 24, 31, 0, 1,
      ".z.z.v0d.s0a2aAc0a.q0aFb2bAb0a.p0cFa2bAb0a.o0cFa2bAb0a.o0cFa2cAb0a.o0aFb2cAc0a.o0a8a2a0a2bAc0a.o0b.a0a2bAc0a.r0a2bAc0a.q0a8a2bAc0a.q0a8a2bAc0b.o0a8a2b"
      "Ae0b.m0a8b2bAf0a.l0a8a2cAc2aAc0a.j0a8b2bAb2dAc0a.i0a8a2f0a2bAc0a.j0g2cAc0a.j0g2cAc0a.j0a8a0aFb0a2cAd0a.k0a8a2eAd0a.m0a8b2dAb0a.o0e2bAb0a.n0a8a2b0b2aAb"
      "0a.n0a8a2a0a2b0a2aAb0a.p0a2dAb0a.p0a2aAd0a.z.a" },
    { 24, 32, 0, 0,
      ".z.z.z.z.z.p0d.s0a2aFb0b.r0aAbFb0b.p0a2aAcFc0a.o0a2aAf0a.o0a2bAd0a.q0a2bAd0a.q0a2cAc0a.q0b2bAc0h.k0a2aAd0a2aAe0a.j0a2bAk0a.j0a2aAk0a.j0a2bAi0b.k0a2cAe"
      "2a0d.j0a2bAd8a0cFb0b.i0a2bAd2a0cFa2aAa0a.j0a2bAe2bAc0a.j0a2bAj0a.j0a2dAf2a0a.l0a2c0aAb0a2a8a0c.l0b2a0aAb2a0bAa2b0a.m0cAa2b0aAa2b0a.n0aAc2a0d.o0aAa2c0a"
      ".s0d.z.d" },
    { 32, 30, 0, 2,
      ".z.z.z.k0d.z.a0a2bAb0a.y0a2bAbFb0a.w0a2bAbFa0c.w0a2aAcFa0c.v0a2bAcFa0c.u0a2bAdFb0a.u0a2bAc0aAa2a0a.u0a2bAc0a.a0b.u0a2bAc0a.x0a2bAd0a.v0b2bAd0a.u0b2cAe"
      "0a.t0a2cAg0a.s0a2cAh0a.r0a2cAj0a.q0a2cAb0a2aAe2a0a.q0a2bAc2a0g.r0a2bAd0g.r0a2bAd2a0aFb0aAa0a.s0a2bAh0a.u0a2aAb2e0a.u0a2bAb0e.v0a2aAb0b2bAa0a.u0a2bAa0a"
      "Ab0a2aAa0a.u0a2bAd0a.y0a2bAc0a.z.u" },
    { 24, 34, 0, 0,
      ".i0e.r0aAe0a.p0aAa2aFcAb0a.o0a2aFb0bFaAa0a.o0a2aFa0cFaAa0a.o0a2aFa0cFaAa0a.o0a2aAaFcAa2a0a.p0a2e0a.r0e.s0a2aAb0a.s0a2aAb0a.s0a2aAb0a.r0a8a2aAc0a.q0a2b"
      "Ac0a.q0a2aAd0a.o0b2bAe0a.m0a8a2bAg0a.k0a8a2dAa2aAe0a.i0a8a2cAj0a.h0a8a2b8aAf8aAc0a.h0a8a2b0a2aAe0aAc0a.h0a8a2b0hAc0a.i0a2b8a0bFb0b8aAb0a.j0a8a2aAa2a0a"
      "Fb0bAb2a0a.k0b2bAf2a0b.j0a8b0a2g0aAb0a.i0a8b0a2aAb0a2bAa0aAb0a.i0a8a2cAa0a.a0a2aAd0a.j0a2bAb0a.a0a2bAb0a.l0d.c0d.z.z.z.y" },
    { 32, 29, 0, 2,
      ".z.z.z.z.z.z.z.z.z.z.i0e.z0a2aAd0a.x0a2aAf0a.w0a2aAa2cAb0a.w0a2bFc2aAa0a.w0a2aFb0bFaAa0a.v0b2aFa0cFa2a0a.u0a8a2a0aAa0cAa0aAa0a.s0a8a2c0eAc0a.q0a8a2cAj"
      "0a.p0a8a2b8aAf8aAc0a.p0a8a2b0a2aAe0aAc0a.p0a8a2b0hAc0a.q0a2b8a0bFb0b8aAb0a.r0a8a2aAa2a0aFb0bAb2a0a.s0b2bAf2a0b.r0a8b0a2g0aAb0a.q0a8b0a2aAb0a2bAa0aAb0a"
      ".q0a8a2cAa0a.a0a2aAd0a.r0a2bAb0a.a0a2bAb0a.t0d.c0d.k" },
    { 24, 32, 8, 0,
      ".z.z.l0d.s0a2aAc0a.q0aFb2aAc0a.p0bFb2aAc0a.o0cFa2aAc0a.o0cFa2aAc0a.o0aFb2aAd0a.p0a2cAc0a.q0b2aAb0a.q0b2bAb0a.o0b2cAc0a.n0a2dAc0a.m0b2dAd0a.l0a2dAe0a.m"
      "2dAf0a.m2dAe0b.m2c8a2aAe0a.m2d0a2aAd0a.m0d8a2bAc0a.mFb0b2cAc0a.h0a.dFb0a2dAc0a.g0a2a0e2eAc0a.h0a2a0a2aAa0b2dAc0a.i0a2a0a2aAb0a2cAc0a.k0b2aAc2bAb0b.m0a"
      "2bAa2b0c.p0a2c0a.t0c.z.z.j" },
    { 24, 31, 0, 1,
      ".z.z.z.x0d.s0a2aAc0a.q0aFb2aAc0a.p0bFb2aAc0a.o0cFa2aAc0b.n0cFa2aAe0a.m0aFb2aAg0b.l0a2cAb0aAe0a.l0e2bAe0a.p0a2bAe0a.p0a2bAe0a.p0a2bAe0a.o2cAf0a.n2dAe0b"
      ".m2c8a2aAe0a.m2d0a2aAd0a.m0d8a2bAc0a.mFb0b2cAc0a.h0a.dFb0a2dAc0a.g0a2a0e2eAc0a.h0a2a0a2aAa0b2dAc0a.i0a2a0a2aAb0a2cAc0a.k0b2aAc2bAb0b.m0a2bAa2b0c.p0a2c"
      "0a.t0c.z.h" },
    { 32, 32, -8, 0,
      ".z.z.x0d.z.a0a2cAa0a.y0a2cAaFb0a.w0a2cAaFb0b.w0a2cAaFa0c.w0a2cAaFa0c.w0a2dAaFb0a.w0a2cAc0a.y0a2bAa0b.z0a2bAb0b.y0a2cAc0b.x0a2cAd0a.w0a2dAd0b.v0a2eAd0a"
      ".u0a2fAd.v0a2eAd.v0a2e8aAc.u0a2dAa0a2d.u0a2cAb8a0d.u0a2cAb2a0bFb.u0a2cAc2a0aFb.d0a.q0a2cAe0eAa0a.q0a2cAd0bAb0aAa0a.r0a2cAb2a0a2aAb0aAa0a.s0b2cAa2bAb0b"
      ".v0c2aAd0a.z0a2c0a.z.b0c.z.z.s" },
    { 32, 32, 8, 0,
      ".z.z.z.z.z.z.z.x0d.z.a0a2cAa0a.y0a2cAaFb0a.w0a2cAaFb0b.v0b2cAaFa0c.u0a2eAaFa0c.s0b2fAbFb0a.r0a2e0aAa2bAb0a.r0a2eAb0e.r0a2dAc0a.v0a2dAc0a.v0a2dAc0a.v0a"
      "2eAd.v0a2e8aAc.u0a2dAa0a2d.u0a2cAb8a0d.u0a2cAb2a0bFb.u0a2cAc2a0aFb.c0b.q0a2cAe0a.a0cAa0a.q0a2cAd0bAb0aAa0a.r0a2cAb2a0a2aAb0aAa0a.s0b2cAa2bAb0c.u0c2aAd"
      "0a.z0a2c0a.z.b0c.z.y" },
    { 24, 32, 0, 0,
      ".z.z.z.z.r0e.r0aAe0a.p0aAg0a.o0aAa2aFcAb0a.o0a2aFeAa0a.o0a2aFb0bFaAa0a.o0a2aFa0cFa2a0a.p0aAa0cAa0aAa0a.p0eAb0b.p0a2cAd0a.p0a2dAc0a.o0a2bAf0a.n0a2aAg0a"
      ".n0a2aAe2b0a.m0a2bAc8a2a0c.m0a2bAb0f.m0a2bAb8a0cFa0a.m0a2cAb2a0aFa0b.d0a.i0a2bAc2a0c.a0cAa0a.i0a2bAe8a0aAb0aAa0a.j0a2cAc0a2aAb0aAa0a.k0b2eAc0b.n0c2cAb"
      "0a.r0a2c0a.t0c.z.z.d" },
    { 24, 29, 0, 3,
      ".z.z.z.z.z.z.z.z.m0e.r0a2bAc0a.p0a2bAf.o0a2bAg.m0a2bAh0a.l0a2bAb0bAd0a.l0a2bAa0bAc2b0a.k0a2bAc0aAa8a2a0c.j0a2bAe0f.j0a2bFcAb0dFa0a.j0a2aFeAa0a2a0aFa0b"
      ".d0a.e0a2aFb0bFaAa0aAa2a0c.a0cAa0a.d0a2aFa0cFa2a0aAd8a0aAb0aAa0a.e0aAa0cAa0a2bAc0a2aAb0aAa0a.f0g2eAc0b.n0c2cAb0a.r0a2c0a.t0c.z.z.d" },
    { 24, 30, 8, 0,
      ".z.z.z.z.i0e.r0a2aAd0a.p0a2dAc0a.o0a2bFcAb0a.o0a2aFeAa0a.o0a2aFa0bFbAa0a.o0a2aFa0cFaAa0a.n0a2a0a2a0c2a0a.n0b2b0e.n0a2dAc0a.n0a2cAd0a.n0a2cAe0a.n0a2bAf"
      "0a.n0a2bAf0a.n0c2a8aAe0a.m0fAd0a.m0aFa0c8aAd0a.h0a.d0bFa0a2aAe0a.g0a2a0c.a0c2aAe0a.h0a2a0a2aAa0a8aAf2a0a.i0a2a0a2aAb0a2bAd0a.k0b2aAg0b.m0a2bAb2a0c.p0a"
      "2c0a.t0c.z.k" },
    { 24, 29, 8, 3,
      ".z.z.z.z.z.z.z.z.v0e.r0a2cAb0a.p2cAe0a.n2cAf0a.m0a2bAb2cAc0a.l0a2bAb0b2bAb0a.l0a2bAc0b2aAb0a.l0c2a8aAa0a2bAc0a.k0f2bAe0a.j0aFa0d2aAaFcAb0a.e0a.d0bFa0a"
      "2a0a2aFeAa0a.d0a2a0c.a0c2aAa0a2aFa0bFbAa0a.d0a2a0a2aAa0a8aAd0a2aFa0cFaAa0a.d0a2a0a2aAa2a0a2bAc0aAa0cAa0a.f0b2aAg0g.h0a2bAb2a0c.p0a2c0a.t0c.z.z.i" },
    // ---- skin 3: red and black girl ----
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0aCa0j.l0a4aCa0a8a6a8b6a8a0b.l0b4a0aFa0a6b0aFa0b.l0bCa0aFb7bFb0b.l0c7aFf7a0a.m0a8a7bFd7a0a.o0b7d0b.p0a8b7b8a0a.p0a4a"
      "Ce4a0a.o0aCg0a.n0aCd0aCc0a.n0aCc0a4aCc0a.n0a7aFb0a4aCc0a.n0a7aFb0a4aCc0a.n0a7bFa0a4aCb4a0a.o0a7aFb0a4b8aFa0a.n0bFc8c0aFa0a.n0a7aFb8a0a8a0a7a0a.n0c8b0a"
      "8a0b.o0c4a8a0a8a0a.p0c8b0a8a0a.p0c8b0a8a0a.p0c8b0a8a0b.o0c8b0b4a7a0a.n0c8a4a0a4a7c0a.l0a4a0b4bFa7a0a7a0a.m0a4eFb0b.n0aFf7a0a.h" },
    { 24, 30, 0, 1,
      ".m0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b4a0aCa0g.k0a8a4aCa4bCa0b8c0a.k0a8a4a0a4a0a4a0c6a0a.l0a8a4a0cCa0a7aFa0aFa0a.k0a8a0f7aFb0a.m0a8a0d8a7aFb0a.n0f"
      "8a7b0a.n0a4cCa7a0c.n0a4aCe4a0a.o0a4aCf0a.n0a4aCb0a4aCc0a.n0a4aCb0a4aCc0a.n0a7aFb0bCb0aFa0a.m0a7bFb0d7a0a.n0a7aFe0b.o0b7bFc0a.o0e7c0b.n0b8a0e8b0a.l0a7a"
      "4a0f8b0a.l0a7a4a8a0d8b0a.m0aFa4b8a0a8a0c.l0cFa4b0d.m0a7a4a0aFd0a.o0a7a4b0aFb7a0a.o0a7a4c0d.p0a7f0a.j" },
    { 24, 30, 0, 2,
      ".l0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a4a0aCa0h.k0a8a4cCa0c8c0a.k0a8a4b0a4a0b8a6a8a0a.l0a8a4a0bCa0a7aFa0a6aFa0a.k0a8a0e7aFc0a.m0a8a0d7aFc0a.m0g8a7b"
      "0a.l0b4aCd7a0c.k0bCi0c.i0a7aFbCh7aFb0a.h0a7aFa7a4a0a4aCe7aFb0a.h0a7aFa0a8a4bCd0a7bFa0a.h0a8aFb0a4aCe0a8a0b.j0a7aFb0bCc0c.l0a7aFb7aEa0a4aCa0a.o0c7aEa7a"
      "0b.l0h7aFb0b.j0a7a4b0eFa4a0a8b0a.i0a7a4b0d8a0d8b0a.h0a7a4b0b8b0e8b0a.h0a7a4c0a8a0a.a0d8b0a.i0a7c0b.b0d8a0a.k0a7b0a.c0c8b0b.k0b.c0a4b0b4bFa0a.o0a4fFb0a"
      ".n0a7aFf7a0a.d" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b4a0aCa0g.k0a8a4aCa4bCa0b8c0a.k0a8a4a0a4a0a4a0c6a0a.l0a8a4a0cCa0a7aFa0aFa0a.k0a8a0f7aFb0a.m0a8a0d8a7aFb0a.n0f"
      "8a7b0a.n0a4cCa7a0c.n0a4aCf0a.o0aCg0a.n0a4aCb0aCd0a.n0a4aCb0aCc0a.o0a7bFa0aCc0a.o0a7aFb0aCc0a.o0a7aFb0e.p0a8a7aFd0a.p0b7bFc0a.o0e7c0a.o0c7aFa0c8a0a.l0e"
      "4a0a8a0a8b0a.k0a7a4a0d8b0c.l0a7a4a0d8b0b.n0a8a0c8b0a.o0a8a4a0c8a0a.p0a7a4a0b8a0b.p0aFa4b0b7a0a.q0aFa4cFb0a.q0aFe0a.m" },
    { 24, 29, 0, 2,
      ".l0f.q0b8e0a.o0b8a0e8a0a.m0b8a0g8a0a.k0b8a0b4a0a4a0e.k0b8a0a4aCa4aCa0a8c0a.k0b8a0a4a0a4b0a8a0b.l0b8a0a4a0bCa0a7aFa0a.l0i7aFa0a.m0h7b0a.k0l.a0b.g0b4c8b"
      "Cc4a0a.b0aFb0a.e0a7a4hCb4a0bFc0a.e0a7b0b4fCb0aFb7b0a.f0a7b0a4gFb7b0b.h0c4d0a4b7c0b.k0a4dCa0e.m0b4bCb0a.p0aFaEa0a4c0a.o0aFa4aFa0a8c0a.o0b4a0a8e0a.m0e8b"
      "0b8b0a.k0a4a0d8b0c8b0a.i0a7a4a0b8c0d8b0a.i0a7a4a0a8c0f8a0a.i0a7a4c0b.a0e8a0b.h0a7aFa4b0a.b0a4a0c8a4a7a0a.h0a7aFb0a.b0a4f7b0a.h0c.c0a7h0a.c" },
    { 24, 31, 0, 0,
      ".f0g.p0b8f0a.n0b8a0f8a0a.l0b8a0h8a0a.k0a8bCa0aCa0d8b0a.k0a8a4bCa4aCa0b6a7a0a.l0a8a4a0a4a0a4a0aFa0a6aFa0a.k0a8a4a0cCa0aFc0g.g8a0fFc0aFf0a.e0b8a0d8a7c0a"
      "7cFa7aFb0a.d0a4a0e7aFa8a4a0gFa0a.c0a4aCfFaCb4a0a.f0a.c0a4aCj4a0a.j0a4aCb0a4aCg0a.i0a7aFb0b4bCf0a.i0a7aFb0eCd4a0a.i0a7aFb0b.a7b0aCb8b0b.i0a7aFcEa7b0a8e"
      "0b.h0a7aFa7bEa7a0a8g0a.h0aFb0bFa7a0a8c0a8c0b.h0d4aFa0a8b0c8c0a.j0d8c0e8a0a.i0e8b0a.a0d8a0a.h0a4a0c8b0a.a0a4a0d.h0a4b0c8a0a.a0a4b0d.h0a7a4a0e.a0a7a4c0a"
      ".i0a7a4d0a.b0a7a4d0a.h0a7a4d0a.c0a7aFc0a.i0a7aFc0a.d0a7aFa7a0a.i0a7aFb7a0a.e0c.k0d.q" },
    { 24, 31, 0, 0,
      ".f0g.p0a8g0a.n0a8a0g8a0a.l0a8a0aCa0g8a0a.k0a8a4bCa0b6a7b6a8a0a.k0a8a4a0a4a0aFa0a6b0b.l0a8a0bCa0aFb7bFa0a.l0a8a0dFe0a.m0a8a0b8a7aFc7a0a.m0e8a7c8a0c.i0b"
      "4aCc4a7a8c0a4c0b.f0b8aCf7aCc0a4a7aFb0a.d0b7b8aCa4bCf4a0a7aFc0a.c0aFd0a4cCe4a0dFb0a.b0aFa7b0c4bCf0a.c0aFa0a.b0aFa0b.c0bCf0a.d0a.c0b.d0a7b0aCe0a.n0aEa7a"
      "0a8e0a.m0aFa7a0a8g0a.l0a4aFa0a8c0a8c0a.i0f8c0c8c0a.g0a4a0e8b0a.a0c8b0a.f0a7a4a0d8b0a.b0c8b0a.f0a7a4a0f.c0c8b0a.f0a7a4a0d.d0a4a0b8a0a.g0a7a4d0a.c0a4b0d"
      ".h0a7aFc0a.c0a7a4c0a.i0a7aFb7a0a.c0a7a4c0a.j0d.d0a7aFc0a.s0a7c0a.t0c.i" },
    { 24, 32, 0, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.m0a8a0a4a0f8a0a.l0a8a4bCa4a0d8a0a.l0a4a0aCa4aCa0d8a0a.l0a4a0bCa0b6a0c.m0a8a0b4a0aFa0a6a7a.k0c.a0a8a0b7aFd0a.h0cCb0eFc7a0a.h0a"
      "Fc0aCc4a7a8b7b8a0b.f0a7aFb8a0a4aCd7aCa0c8aCa4a0a.d0a7a0e4a8aCk0a.d0a.e0a4aCg4b7aFa0b.i0cCf0a8a7c0a.h0a7c0aCd0a.a0a8a7aFb0a.f0aFb7a0a8bCc0a.b0aFa7aFa7a"
      "0a.f0a4a0b8e0b.b0c7a0a.e0d8g0b.d0a.e0d8d0b8c0b.h0a4a0c8c0d8c0a.g0a7a4a0f.a0d8b0a.g0a7a4a0e.d0c8b0a.f0a7a4c0a.f0c8b0a.f0a7aFc0a.g0c8a0a.f0a7aFb7a0a.f0a"
      "4b0c.g0d.g0a7a4c0a.r0a7a4c0a.r0a7aFc0a.s0a7aFa7a0a.t0c.z.c" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0jCa0a.l0b7a6a7b6a7a0aCa4a0a.l0bFa0a6b0aFa0a4a8a0a.l0bFb7bFb0aCa8a0a.l0a7aFf7a0a8a0a.m0a7aFd7b8a0a.o0b7d0b.q0a8a7b8b"
      "0a.p0a4cCc4a0a.o0a4dCc0a.o0a4eCc0a.n0a4c0a4aCc0a.n0a4d0a7aFb0a.n0a4d0a7aFb0a.n0a4d0a7aFa7a0a.m0aFa0a4c7aFb0b.l0aFa0dFc7a0a.m0a7a0dFb3a8a0a.n0e8a0b8a0a"
      ".o0b8a0c8a0a.p0b8a0c8a0a.p0b8a0c8a0a.p0b8a0c8a0a.n0d8a0c8a0a.m0a8a7a4b8a0c8a0a.m0a7b0a7a4b7c4a0a.n0a7b4f0a.n0a7eFc0a.g" },
    { 24, 30, 0, 1,
      ".e0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0dCa0aCa0b8a0a.k0a8b0b4bCa4aCa0a8a0a.l0a6a0b4a0a4a0a4a0a8a0a.k0aFa0aFa7a4a0cCa0a8a0a.l0aFb7a0f8a0a.l0aFb7a0e"
      "8a0a.m0a7b0g.o0c7a4a8aCb4a0a.o0a4cCd0a.o0a4eCc0a.n0a4c0a4bCb0a.n0a4d0a4aCb0a.m0aFa0a4c0a7aFb0a.m0a7a0a4b0b7aFb0a.n0d7bFb7a0a.o0aFb7aFb7a0a.o0bFc7b0a8a"
      "0a.m0c7c0e.m0f8c4a0a.n0d8c7a4b0a.n0e7a8a4aFa0a.p0d4bFa0b.q0a7a4bFa0a4a0a.p0a7bFa0a4b7a0a.p0a7a0a4b7a0a.p0a7e0a.g" },
    { 24, 30, 0, 2,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0eCa0aCa0a8a0a.k0a8b0c4bCb0a8a0a.l0a7a6a0b4a0a4b0a8a0a.k0aFa6a0aFa0a4a0bCa0a8a0a.l0aFc7a0e8a0a.l0aFc7a0d8a0a"
      ".m0a7c0g.n0c7a4bCd0b.k0c4cCg0b.h0aFb7a4e0aCb4aFb7a0a.g0aFb7a8a4e8a0a8bFb0a.g0aFa7b0a8a4e0a8a7aFb0a.h0b8a0a8a4eCa0a7aFa7a0a.j0c8b4c0aFc7a0a.l0c8c0aFb7a"
      "0a.n0d8b0c.n0e8b0a8a0a.m0d8d0a8b0c.i0d8d0c8a0a4a7a0a.h0d8a0g4b7a0a.h0d8b0d4a8a4b7a0a.i0d8a0a.b0a7a4b7a0a.i0e8b0a.b0a7b0a.i0a7a4b7c4b0a.b0b.i0a7b4g0a.m"
      "0a7eFd0a.i" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0dCa0aCa0b8a0a.k0a8b0b4bCa4aCa0a8a0a.l0a6a0b4a0a4a0a4a0a8a0a.k0aFa0aFa7a4a0cCa0a8a0a.l0aFb7a0f8a0a.l0aFb7a0e"
      "8a0a.m0a7b0g.o0c7a4a8d0a.o0a4cCd4a0a.n0a4dCd0a.n0a4d0a4aCc0a.n0a4d0a4aCb0a.n0a4d0a7bFa0a.n0a4c0b7aFb0a.n0d7aFc7a0a.n0aFb7aFb7b0a.n0bFc7b0b.o0b7c0b8b0a"
      ".n0g8a0b.n0b8a0c8b0d.m0e8b0b4a7a0a.m0e8b0a4a7a0a.o0d8b0b.q0f.r0eCa0a.p0a8a7a0b4bFa0a.n0a7b4dFa0a.o0a7eFa0a.d" },
    { 24, 29, 0, 2,
      ".f0f.q0a8f0a.o0h8a0a.m0j8a0a.l0dCa0aCa0c8a0a.l0a8a0a4bCa4aCa0b8a0a.m0b4a0a4a0a4a0b8a0a.m0aFa7a0cCa0b8a0a.m0aFa7a0f8a0a.m0a7b0e8a0a.l0b.a0l.h0aFb0a.b0a"
      "4aCc8bCc0b.f0aFc0b4aCg4bCaFa0a.e0a7cFa0aCh0b7aFa0a.f0a8a7aFcCg0a7b0a.h0b7bFaCa4a0a4aCc0c.k0a7b0b4bCc0a.n0d4bCc0a.q0h.p0e8b0a.o0e8c0b.m0c8a0b8b0d.l0c8a"
      "0b8eCa0a.k0c8a0c8d4aFa0a.j0c8b0e4bFa0a.i0e8a0a.a0b4cFa0a.h0a8a4a8b4b0a.a0a4c7aFa0a.g0a7b4e0a.a0a7bFb0a.h0a7g0a.b0d.e" },
    { 24, 31, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.l0g4a0c8a0a.k0a8b0a8b4cCa0a8a0a.l0a7b6a8a4a0aCa4aCa8a0a.l8aFa6a0a7a4a0c4a8a0a.f0g8aFc0dCa8a0a.e0aFf0aFc7a0d8a0a.e0aFb7aFa7c0a"
      "7c0e8a0b.d0aFa0g4a8a7b0eCa0a.e0a.f0a4gCd0a.k0a4hCd0a.j0a4h0a4aCb0a.j0a4gCa0b7aFa7a0a.i0a8b4dCa0b7bFa7a0a.h0d8b4b0a.a0a7aFb7a0a.g0kFc7a0a.h0d8a0c8b0a7b"
      "Fb0a.g0d8b0d8b0bFb0a.g0c8c0d8b0d.h0c8b0f8b0a.j0c8b0a.a0d8b0b.j0c8a4a0a.a0d8b4a0a.i0d4a7a0a.a0c8b4aFa0a.i0a4c7a0a.a0d8a4aFa0a.i0a4c7a0a.b0d4aFa0a.i0a7c"
      "0a.c0a4dFa0a.j0c.d0a4cFb0a.q0a7bFb0a.s0d.c" },
    { 24, 30, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.l0a8a0gCa0a8a0a.k0a8a6a7b6a0bCa4b8a0a.l0b6b0a7a0a4a0a4a8a0a.l0aFa7bFb0aCa0b8a0a.l0aFe0d8a0a.l0a7aFc7a8a0b8a0a.k0c8a7c8a0f.h0b"
      "4aCb4a8c7a4aCd0b.f0bFa7a4d8a7a4bCdFa7a0a.d0aFc0a7a0a8a4h7bFa7a0a.b0aFb7aFa0c8a4fCa0a8aFc0a.b0aFa0c.b0a4fCa0c7bFa0a.c0a.d0a8a4eCa0a.c0bFa0a.h0a8eCb0a.e"
      "0b.h0j.m0h8b0b.l0c8b0c8c0a.k0c8c0c8c0d.h0c8b0a.a0c8d0a4a0a.g0c8b0a.b0d8cFa0a.g0c8b0a.c0fFa0a.h0c8a4a0a.d0dFa0a.h0dFa0a.d0a4cFa0a.h0a4cFa0a.d0a7bFa0a.i"
      "0a4cFa0a.e0c.j0a7bFa0a.t0c.m" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0fCa0a8a0a.l0f4aCa4aCa8a0a.l0f4a0aCa0aCa0a.m0c6a0b4a0b4a0a.n7a6a0aFa0a4a0b8a0a.m0aFd7a0g.l0a7aFc0dCa7b0a.j0b8a7b8bCc4aFc"
      "0a.g0bCa8a0cCa4bCa4a7bFc0a.e0a4aCa4j0b8aFb0a.e0a8a7a4a8a4h0a.a0c.e0a8b7a0a8a4fCa0a.i0a7aFa7a0a.a0a8a4eCa0a.h0a7aFa7aFa0a.a0a8b4a0e.h0a7a0c.a0f8b0b.i0a"
      ".c0g8c0b.k0c8b0d8b0c.i0c8c0d8d7a0a.h0c8a0c.a0c8cFa0a.g0c8a0b.d0eFa0a.g0c8a0b.e0a4cFa0a.g0e.f0a4cFa0a.g0c4a7a0a.e0a7bFa0a.g0a4d7a0a.f0c.h0a7a4c7a0a.p0a"
      "7e0a.r0a7c0a.t0c.z.p" },
    { 24, 30, 0, 2,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a4a0a8a0a6b0a8a0a4a0a.l0a4a0aFb7bFb0aCa0a.l0a4a0aFf0a4a0a.l0c7aFd7a0c.l0b8a7f8a0b.m0b8a7bFa7a8a0b.o0a8b7b8b0a.o0a4aCf4a0a.m"
      "0aCj0a.l0aCj0a.k0a4aCa8a4aCe8a4aCa0a.j0a7aFa8a4aCe8a7aFa0a.j0a7aFa0a4aCe0a7aFa0a.j0a7aFa0a4aCe0a7aFa0a.j0a7b8a0a4e0a7aFa0a.j0a7aFaEa0a8e0aFb0a.j0aFbEa"
      "0a8b0a8b0aFb0a.k0aFb0a8a0c8b0b.m0a4a8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a4a0e8a4a0a.m0a4e8a4d0a.k0a7aFc4b8a4aFc7a0a.j0a7aFd7a8a"
      "7aFd0a.e" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0a4a0hCa0a.l0aCa0a6b8b6b0a4a0a.l0a4a0aFa0a6b0aFa0aCa0a.l0a4a0aFb7bFb0a4a0a.l0cFf0a8a0a.l0b8a7aFd7a8a0b.m0b8a7d8a0b.o"
      "0a8b7b8b0a.n0b4aCf4a0b.k0a4aCk0a.i0a4aCb4aCf4aCbFa0a.g0a7aFa4aCa8a4aCe8a4aFc0a.f0a7aFa0b8a4aCe8a0b7aFa0a.f0a7bFb0a4aCe0a7aFb7a0a.g0a7bFa7a4aCe7aFa7b0a"
      ".j0aFb4fFb0b.l0c8e0b.n0aEa0a8b0a8c0a.m0aFb0a8a0c8b0a.n0a4a8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a4a0e8a4a0a.m0a4e8a4d0a.k0a7aFc4b"
      "8a4aFc7a0a.j0a7aFd7a8a7aFd0a.e" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0a4a0hCa0a.l0aCa0a6b8b6b0a4a0a.l0a4a0aFa0a6b0aFa0aCa0a.l0a4a0aFb7bFb0a4a0a.l0cFf0a8a0a.l0b8a7aFd7a8a0b.m0b8a7d8a0b.o"
      "0a8b7b8b0a.n0b4aCf4a0a.l0a4aCfFaCc0a.j0a4aCb4aCc7aFa7aFaCb0a.h0a7aFa4aCa8a4aCb7aFc4aFa0a.h0a7aFa0b8a4aCb0a7aFb7aFa0a.h0a7bFb0a4aCc0a7aFc0a.i0a7bFa7a4a"
      "Cd0a7b0a.l0aFb4f0b.n0c8e0b.n0aEa0a8b0a8c0a.m0aFb0a8a0c8b0a.n0a4a8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a4a0e8a4a0a.m0a4e8a4d0a.k0a"
      "7aFc4b8a4aFc7a0a.j0a7aFd7a8a7aFd0a.e" },
    { 24, 20, 0, 12,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0a4a0hCa0a.k0aFb0h4a0a.h0b7aFc0a7a6a7b6a7a0aCa0a.g0a7aFb7c0a7a0a6b0aFa0a4a0b.f0a7c0c8a7aFa7bFb8a0a7aFa0b.d0a8a4c0b8a"
      "7aFd7a8a0a7a0aFb0a.d0c8b4a0a8a7d8a4b0bFb0a.f0b8e4b8a4a8c0a7b0a.e0f8d0h.e0d8b0b8b0b8d0b.e0d8b0i8d0a.d0c8b0c.c0e8d0a.c0c8b0a4a0a.e0e4b0a.b0a4g0a.f0a4c7a"
      "Fb0a.a0a7aFb7a4aFa0a.g0a7bFd0a.a0aFe0a.q" },
    { 24, 28, 0, 4,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.h0a.b0kCa0a.g0aFa0bFa0b8a6a8b6a8a0aCa4a0a.g0a7a0a8a7a0b7a0a6b0a7a0a4a8a0a.h0a8a7aFa0b7aFa7bFb0aCa8a0a.h0a7aFa0c7aFe0b"
      "8a0a.i0a7aFa0a8bFd7a0a8a0a.k0a7aFa0a8b7dFa0b.l0b4c8a7b8bCa4a0a.m0a4eCe0a.m0a8a4fCaFb0b.l0a8a4c8b4a7aFb7a0a.l0a4dCa0aFa0a7aFa7a0a.j0c4bCc0a.a0c.j0j.m0d"
      "8a0c8b0b.l0c8a0d8c0a.l0c8b0d8b0b.l0c8b0c8c0a.m0h8b0a.l0a4c7a0a.a0c8a0a.l0aFc8a0a.a0c8a4a0a.q0a4e0a.q0a7aFb4aFa0a.q0a7aFc7a0a.c" },
    { 32, 22, 0, 1,
      ".l0g.x0a8g0a.v0a8a0g8a0a.u0k.t0a4a0i4a0a.s0a4a0bFb0aFb0b4a0a.a0a.a0b.i0a.a0a.b0a4a0aFa0a8aFa0a8aFa0a4a0a.aFa0aFb0a.g0aFa0aFa0a.a0a4a0aFa0bFa0bFa0a4a0b"
      "Fb7aFb0a.e0aFd0e7aFb7aFb7a0cFb7cFa0a.e0aFc7b8a0c7b0c7a0c7aFc7aFa0a.g0aFa7a8a7aFa7a4a0a8aFa8cFa4a0aCaFa7c0b.i0d7aFaCb8bFcCb4b0d.n0c8a4h0c.t0a8b4e0c.e0b"
      ".h0c.a0d8e0b8b0b.b0aFb0a.f0a7aFb0b8c0b8a0c8e0bFb7aFa0a.e0a7bFa4b8d0f8e4a7b8b0a.e0a8cFa4b8a0j8b4b7a8b0a.g0a8cFa4b0l4a7b8b0a.h0a8cFa0b.a0d.d0b4a7a8b0a.j"
      "0a8b0b.l0a7a8b0a.k0c.n0c.e" },
    { 24, 25, 0, 7,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0l.l0a4a0h4a0a.l0a4a0aFb0aFb0b4a0a.l0bFb0a8bFb0a4a0a.l0bFb0cFb0a4a0a.l0cFb0aFb0d.m0a8a0bFa0b8a0b.n0b7aFa0aFb8a0b.m0a4b8a0aFb"
      "0a4a0aCa0a.l0a4d0b4bCb0a.l0a4aCa0b8b0bCaFa0a.l0a4aFb4e7aFa0a.m0a7aFc7bFa7a0b.m0b8a7a8a7a8a7a0b.n0h8a0a.n0c8b0b8b0a.m0d8b0b8b0a.m0d8b0b8c0a.k0a4a0b8b0d"
      "8c0a.i0a7a4a0b8a0b.a0d8aFa0a.h0a7bFa0c.c0cFb.j0a7aFb7a0a.b0a7aFc0a.h" },
    { 32, 30, -8, 2,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.t0a8a0e4a0aCa0a8a0a.s0a8b0c4bCa4aCa8a0a.t0a7a6a0b4a0a4a0a4a8a0a.i0b.h0aFb0aFa7a4a0cCa8a0a.g0bCa4a0c.f0aFc7a0e8a0a"
      ".f0aCa4a0aCa4c0a.e0aFc7a0f.gEb4b7b4c0f7c0h.f0a6a4a0a8a4a0aFb7a8a0aFc0c7a4bCe0b.e0bCa4a0b8aFb7a0a7c4a8b4bCb4aCb4a7b0a.f0b.b0aFc0f8a4gFc7a0a.j0c.f0a8b4c"
      "8a0a7aFb7a0a.t0a4a8a4cCa0aFb0a.u0a8a4e0c.w0a4e0a.y0d8c0a.w0d8d0a.v0c8f0a.u0c8e0c.u0b8c0c8a0a8a0b.s0b8b0d8e0b.q0b8b0f8c4a7a0a.p0c8b0a.a0f4a7a0a.q0c8a0a"
      ".c0a4d7a0a.n0a7a4a7c0a4a0a.a0a8a7b4a7a0a.n0a7b4f0a.a0a7d0b.n0a7dFd0a.i" },
    { 32, 31, -8, 0,
      ".p0g.x0a8f0b.v0h8a0b.t0g4a0aCa8a0b.s0a8b0c4bCa4aCa8a0a.t0a7a6a0b4a0a4a0a4a8a0a.i0b.h0aFb0aFa7a4a0cCa8a0a.g0bCa4a0c.f0aFc7a0e8a0a.f0aCa4a0aCa4c0a.e0aFc"
      "7a0f.gEb4b7b4c0f7c0g.g0a6a4a0a8a4a0aFb7a8aFd0c7b4bCc0c.f0aCa4a0b8aFb7e4fCeFb0b.e0b.b0aFc0e8a4h7cFb0a.i0c.d0a8b4g0a7aFd0a.p0a8a4f0c7bFb0a.p0a8b4dCa0a.b"
      "0cFa0a.q0a8a4eCa0a.d0a.q0c8a4c8aCa0a.u0g8b0b.u0b8c0b8c0a.t0b8c0c8c0b.s0b8b0b.a0b8c0a.s0c8b0e8b0b.s0e7a0d8b0b.s0b4b7a0f8a7a0a.s0a4b7a0a.a0eFa0a.s0a4b7a"
      "0a.b0dFa0a.s0a7c0a.b0a4cFa0a.t0c.c0a4cFa0a.z0a7aFb7a0a.z.a0d.c" },
    { 32, 29, 0, 2,
      ".l0f.y0a8f0a.w0a8a0f8a0a.v0j.u0a4a0h4a0a.t0a4a0hCa0a.t0a4a0a6b8b6b0a4a0a.t0cFa0aFb0aFa0a8a0g.o0bFb7bFb0c7aFb7aFb0a.n0a7aFf0aCbFa7b0a7bFa0a.n0a7aFd7aCa"
      "4c7a0eFa0a.l0a4j0b.e0a.m0a4aCd4d0a.u0a4aCe4c0a.u0a4aFb4aCc4b0a.u0a7aFb4bCa8b4a8a0a.u0a7aFa0a8g0a.t0a7aFa0a8b0b8c0a.t0b7aFa0e8c0a.r0b8a0a4b0a.a0c8b0a.r"
      "0b8a0a4b0g8a0a.p0c8a0a4a7a4a0a.a0d8a0a.p0b8a0a4a8a7aCa4a0a.a0e.p0b8a0aCa0a4a0aCa0a.a0a4c0a.p0a4a8b0a4c0a.b0a4c0a.o0a4c0b6aEaCa0a.b0a7c0a.o0a7a4c0bEa0a"
      ".d0c.q0a7aFb.b0a.z0c.s" },
    { 24, 40, 0, -8,
      ".j0aEa0a.t0aCaEa6a0a.s0a4c0a.r0aCa0a4a0aCa0a.q0a4aCa7a8a4a0a.r0b7a4a0a.r0aFb7a4a0a.r0aFc4a0a.r0aFb4a0d.p0a7aFa0d8a0b.n0a7b0a8c0b8a0a.m0a7aFa0a6a8b6a7a"
      "0c.l0a7aFa0b6b0aFa0aCa0a.l0a7aFa0aFa7bFb0a4a0a.l0a7aFa0aFe0a4a0a.l0a7aFa0aFd7a0a8a0a.l0a7aFa0a7e8a0a.m0a7aCa0a7bFa7b0a.n0a4aCb8b7a4b0a.n0a4aCh0b.l0a4a"
      "Cj0a.k0a4bCe4bCaFb0a.k0a4aCd4b0a4a7aFb0a.j0a7a4aCc4a0a.a0a8a7aFa0a.j0aFbCc4a0a.a0a7aFc0a.h0c8e0a.b0bFb0a.h0b8g0a.b0a7aFa0a.h0b8c0b8c0a.b0b.h0b8c0e8b0a"
      ".k0b8c0a.a0d8a0a.k0b8c0a.b0d8a0a.j0b8b0b.b0d8a0a.j0b8b0b.c0e.j0c8a0a.c0a7a4d0a.i0e.d0a7a4aFb0a.i0a4cFa.e0aFc0a.i0a4cFa.f0c.j0a4bFb.s0a7aFb0a.t0c.m" },
    { 24, 40, 0, -8,
      ".j0aEa0a.t0aCaEa6a0a.s0a4c0a.r0aCa0a4a0aCa0a.q0a4aCa7a8a4a0a.r0b7a4a0a.s0a7aFb7a0a.r0aFd0a.q0aFb4bFa7a0a.o0a7aFb0b7bFa0a.m0bFb0d7aFa0a.m0a7aFa0a6a8b6a"
      "0a7aFa0a.k0a7aFb0b6b0b7aFa0a.k0a7aFb0aFa7bFa0a7aFb0a.j0a7aFb0aFd0a7bFa0a.j0a7aFa7a0aFd0a7bFa0a.j0a7aFb0a7d0a7bFa0a.j0a7aFaCa0a7bFa7a8a4aCb0a.j0a4aCc0a"
      "7aFb0a4aCb0a.j0a8a4aCc4dCa4a0a.l0a4aCe4cCa0a.l0a4bCc4dCa0a.l0a4cCa4cCa4a0a.n0a4aCa4aCa4aCa4aCa0a.n0a4bCa4aCd0a.n0a4aCa4aCe0a.n0a8a4aCf0a.n0c8e0b.n0c8f"
      "0a.m0c8c0a8c0b.l0c8c0a8c0b.l0c8b0a.a0a8c0b.k0b8c0a.a0b8b0b.j0c8b0b.a0b8b0b.j0c8b0b.a0b8c0a.j0c8b0b.b0b8b0b.i0f.c0f.h0a4e0a.b0a4e0a.h0a7aFd0a.b0a4a7aFd"
      "0a.g0a7aFd0a.b0a7bFd0a.c" },
    { 32, 30, 0, 2,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8bCa0aCa0g.s0a8a4bCa4aCa0b8c0a.s0a8a4a0a4a0a4a0c6a0a.t0a8a4a0cCa0a7aFa0aFa0a.h0b.i0a8a0f7aFb0a.f0c4aCa0b.h0a8a"
      "0d8a7aFb0a.e0a4cCa0a4aCa0a.g0p4c7b4bEb.e0b4dCdFe0a8aFc0a4a8a0a4a6a0a.d0a4eCc4b7e0a7aFb8a0b4aCa0b.d0a7a0a4cCa4d8a0f7c0a.b0b.f0a7b0a4e8aCa0a.f0c.l0c4dCb"
      "0a.x0a4eCa0a.x0a4cCb0a.y0d8c0a.w0e8d0a.v0f8c0a.v0h8b0a.s0d8a0e8b0a.q0f8b0e8a0a.p0a7a4a0c8c0e8a0a.p0a7a4a0b8b0b.a0d8a0a.p0a7a4d0a.c0c8a0b.q0a7a4a7b8a0a"
      ".a0a4a0a7c4aFa0a.o0b7d0a.a0a4fFb0a.v0a7cFe0a.m" },
    { 32, 31, 0, 0,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0aCa0aCa0g.s0a8a4bCa4aCa0b8c0a.s0a8a4a0a4a0a4a0c6a0a.i0b.i0a8a4a0cCa0a7aFa0aFa0a.e0c4aCa0b.g0a8a0f7aFb0a.e0a"
      "4cCa0a4aCa0a.g0a8a0n4c7b4bEb.g0b4cCcFf8aFc0a4a8a0a4a6a0a.e0b4dCc4a7e0a7aFb8a0b4aCa0b.e0a7b4dCa4c8a0e7c0a.b0b.g0a7b4a0a4f0a6a.d0c.m0c8a4e8a0a.w0a4e8b0a"
      ".w0a4e8a0a.x0b4d8b0a.v0d8f0a.u0c8c0b8b0a.t0d8b0d8b0a.s0c8b0a.a0c8b0a.r0d8b0e8b0a.q0d8b0b7a0b8a0b.q0a7a0b8b0c7a4b0b.r0a7a0e.a0a7a4b0a.s0a7a0d.b0a7a4b0a"
      ".s0a7a4c0a.b0a7c0a.s0a7a4c0a.c0c.t0a7aFb7a0a.z.a0d.y" },
    { 24, 31, 0, 0,
      ".i0f.c0a.m0a8f0a.a0aFa0a.k0a8a0f8a0bFa0a.j0a8a0h8a0aFa0a.i0a8bCa0aCa0i.i0a8a4bCa4aCa0b8c0a.k0a8a4a0a4a0a4a0c6a0a.l0a8a4a0cCa0a7aFa0aFa0a.k0a8a0f7aFb0a"
      ".m0a8a0d8a7aFb0a.a0a.l0f7c0bFa0a.k0a4aCcFa0cFc0a.k0a4aCdFa0a7aFc0a.j0a4cCb7f8a0a.j0a4e8d0c.k0a4cCa8b0c.m0a4cCd0a.o0a8a0a4aCc0a.p0b7a0e.p0bEaFa4a8b0b.p"
      "0bFa0a8d0a.o0e8d0a.o0a8a0c8c0a.n0c8a0c8b0a.n0a4a0e8a0a.o0c4a0b8a0a.p0b4c7a0a.q0b7a4d0a.q0bFa4bFb0a.r0aFd0a.s0d.j" },
    { 24, 27, 0, 0,
      ".i0f.a0c.m0a8f0aFc0a.k0a8a0f8a0aFb0a.j0a8a0h8aFb0a.i0a8bCa0aCa0g7a0a.i0a8a4bCa4aCa0b8c7aFa.j0a8a4a0a4a0a4a0c6a7aFb0a.i0a8a4a0cCa0a7bFb7aFa0a.i0a8a0fCa"
      "Fb7a0b.k0a8a0dCaFb7a0b.m0dCc4a7a0a.n0a4bCc4b0a.o0a4cCa4b0a.p0a4e0a.p0a4e8a0a.p0a8a4d0d.n0d4a0b8c0a.m0a7aEaFa4a8f0a.l0b7aFa0e8b0a.l0a8a0g8b0a.m0a8a0e8b"
      "0a.o0b4a0b8a0b.p0a4b7b0b.q0aFa4c8a4a0a.q0aFa4bFb0a.r0aFd0a.t0c.i" },
    { 24, 31, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8bCa0aCa0h.j0a8a4bCa4aCa0b8cFb0a.i0a8a4a0a4a0a4a0c6a0aFb0a.i0a8a4a0cCa0a7aFa0aFc0a.i0a8a0f7aFb7aFa7a0a.j0a8a0d"
      "8a7aFb7b0b.k0f7cFa0aFa0a.k0a4aCc4a0aFc7aFa0a.k0a4aCdFc7a0b.l0a4bCc7c0a.m0a4c8b0a7b0a.n0a4d8b0a.p0a4cCc0a.p0a8a4a0bCb0b.p0b7aEa0a8b0b.o0a8a0aEaFa0a8b0a"
      ".p0bFa4a0a8c0a.q0d8b0a.r0d8a0a.r0d8a0a.r0d8a0a.q0a4b0a8a0a.r0a4b7b0a.r0aFa4c8a0a.r0aFa4bFb0a.r0aFd0a.s0d.g" },
    { 24, 27, 0, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8bCa0aCa0g.k0a8a4bCa4aCa0b8c0a.k0a8a4a0a4a0a4a0c6a0a.l0a8a4a0cCa0a7aFa0aFa0a.k0a8a0f7aFb0a.a0a.k0a8a0d8a7aFb0b"
      "Fa0a.k0f7c0bFa0a.k0a8a4bCdFc0a.l0a4aCgFc0a.k0a4bCd4a7d0a.k0a4b8e0d.m0a4d0a8b.p0b7a0a8b0b8b0a.m0bEaFa0c8d0b.l0b4a8a0c8c0a8a0a.l0j8a0a.n0g8b0a.m0a7bFb0b"
      "8b0a.n0a7dFa4a8a0aFa0a.m0a7eFa4a0aFa0a.n0a7dFa0a.a0a.p0b7bFa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".h0e.r0a8e.q0a8a0e.p0a8a0f.p0e8a7a6a.p0c8a6a7a6a0a.p0cFa0a6aFa7a.q0a4a0aFa7bFa.q0dFc.r0a7aFa0d.d0b.k0a7aFe0dFa7a0a.j0a7aFa7aFg4a0b.k0d7bFd4b0a.j0a4d0b"
      "7d4b0a.k0a4a8a0f4c0a.l0a4a8b.d0c.l0b8b0b.c0c.l0b8d0c8c0a.k0c8b0c8e0a.k0c8a0b8e0b.k0aFa4b0b8b0d.l0a7aFa4c0c4bFa0a.k0a7bFc0b4aFb7a0a.l0a7bFb0b4aFb7a0a.m"
      "0a7aFb0a.a0aFb0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.t8d0a.s0d8a0a.r0e8a0a.qCa0aCa0c8a0a.p4aCa4aCa0b8a0a.p0a4a0a4a0b8a0a.p0cCa0b8a0a.j0a.e0f8a0a.i0aFa0a.g0b8a0a.j0aFa0k.l0a7aFdCd8a0a.k0a7bFcCf0a.k0a"
      "8a7dCf0a.l0d8cCd0a.o8b4cCb0a.m0e8cCb0a.l0b8i0a.l0c8d0d.l0k.m0g.q0d4bFc0a.m0a7a0b4aFb7bFa0a.m0a7a0bFa7dFa0a.n0cFa7d0a.r0aFa7a0b.t0b.p" },
    { 24, 27, 0, 0,
      ".o0e.r0e8a0a.p0g8a0a.n0a4aCa0f8a0a.m0b4a0f8a0a.l0b4aCa0f8a0a.l0bCa0h.m0i8a0a.m0h8a0a.j0a7aFa0a4b0d8a0b.k0a7a4bCb4b0cCa4a0a.j0a7a4aCj0a.k0a4aCj0a.j0a7a"
      "4bCh4a0a.k0a7a8aCg4a8a0a.l0a4bCe4b0a.l0d8aCd8a0c.k0c8g0a7aEa0a.j0i8b0c.k0d.d0b8b0a.l0c.e0a8a0a.l0c8a.e8a0a8a0a.j0a4b8b.e8a4b0a.i0a7b4b0a.f7b0a.j0a7b4a"
      "0a.f7a0a.l0a7a0a.g0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.c0f.m0aFa0a.a0a8f0a.l0aFa0b8a0f8a0a.k0aFa0a8a0h8a0a.j0c8a0e4a0aCa0a8a0a.k0a8b0c4bCa4aCa8a0a.l0a7a6a0b4a0a4a0a4a8a0a.k0aFa6a0aFa7a4a0cCa8a0a.l0aFc"
      "7a0e8a0a.j0a.a0aFc7a0d8a0a.j0aFa0b7c0g.j0aFb7a0c7aCd0a.k0aFe7aCf0a.j0a7cFdCe0a.k0c7d4bCc0a.n0c8b4bCc0a.o0a4cCd0a.p0a4bCd0a.o0b4d8b0a.o0c8c0a8a0a.n0b8e"
      "0b.n0b8d0b8a0a.n0b8b0c8a0a.o0c8b0c8a0a.o0d8a0b4a0a.p0dFa0a7a0a.p0b7b4aFa0a.p0a4a8a4bFb0a.p0a4cFb0a.q0aFc0b.s0c.l" },
    { 24, 28, 8, 0,
      ".d0c.a0f.m0aFc0a8f0a.l0aFb0a8a0f8a0a.k0aFa7a8a0h8a0a.j0a7aFa7a0e4a0aCa0a8a0a.j7bFa8a0c4bCa4aCa8a0a.i0aFa7aFa7a6a0b4a0a4a0a4a8a0a.i0aFa7bFa0aFa7a4a0cCa"
      "8a0a.j0b7aFc7a0e8a0a.l0a7aFb7a0d8a0a.m0a7bFaCb4a0c.o0a7a4aCe0a.p0a4bCe0a.p0a4bCd0a.p0a8a4bCc0a.q0a8a4bCc0a.m0d4cCc0a.l0c8d0b8b0a.l0e8f0a.l0g8c0b.l0d8b"
      "0f.m0d8b0d.o0d8a4b0a.q0b7b4b0a.p0a4eFa0a.p0a7a4bFb0a.q0a7aFb0b.s0c.l" },
    { 24, 31, 8, 0,
      ".h0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0b8a0e4a0aCa0a8a0a.i0aFb8b0c4bCa4aCa8a0a.i0aFb0a7a6a0b4a0a4a0a4a8a0a.i0aFb7a6a0aFa7a4a0cCa8a0a.i0a7aFa0aFc7a0e8a"
      "0a.i0a7aFe7a0d8a0a.j0aFc7c0f.k0aFa7aFb0b4aCd0a.l0a7aFcCf0a.m0a7aFbCf0a.n0a7b4dCc0a.p0a8c4aCb0a.o0a8a4cCc0a.o0b8b4aCc0a.n0e8c0a.n0d8d0b.n0c8c0c.n0e8a0b"
      ".p0d8a0b.q0d8b0a.r0d8a0a.r0d4a0a.r0a8a7b4aFa0a.p0a4eFa0a.p0a7a4bFb0a.q0a7aFb0b.s0c.o" },
    { 24, 37, 8, -7,
      ".h0aEa0a.t0aCaEa6a0a.s0a4c0a.r0aCa0a4a0aCa.r0a4aCa7a8a4a.s0b7a4a0a.t0a7a4a0a.s0aFa0g.n0aFa0b8f0b.l0aFa0a8a0f8a0a.m0j8a0a.l0a8a6a0c4a0c8a0a.k0a7aFa0a6a"
      "0a4bCa4a0b8a0a.k0aFc4a0aCa4aCa0b8a0a.j0aFc7a4a0bCa0c8a0a.j0a7aFa7a0d4a0b8a0a.h0b.b0a7b8a0e8a0a.h0aFb0b.a0g8a0a.i0aFc7a0bCc0d.k0a7aFcCg0a.k0a8a7bCa4aCf"
      "0a.l0a8b4bCd4a0a.n0c4f0a.o0b4e0a.o0d4c0a.o0c8d0a.p0b8d0b.o0b8d0b.p0b8b0c.q0c8a0c.r0c8b0b.r0d8a4a0a.r0b7b4aFa0a.p0a4a8a4cFa0a.p0a7a4bFb0a.q0a7aFb0b.s0c"
      ".o" },
    { 24, 37, 0, -7,
      ".z.i0aEa0a.t0a6aEaCa0a.s0a4c0a.r0aCa0a4a0aCa0a.q0a4a8a7aCa4a0a.p0c4a7a0b.p0a8b0a4a7aFb0b.m0a8a0c4aFd0a.l0a8a0e4aFc0a.l0a8a0bCa4b7aFb0b.k0a8a0bCa4aCa0a"
      "Fb0aFa7a0a.j0a8a0b4a0b7aFb0aFa0a.k0a8a0c4a0a7aFa7aFc0a.k0a8a0c7c0a7aFa7a0a.l0a8a0b7c0a7b0a.b0a.k0b7c0a7a0b.a0bFa0a.k0a4aCa7a0a4aCa0b7a0aFa0a.k0a4aCb4a"
      "Ca0a.c0aFa0a.k0a4bCa4aCb.d0a.l0a4bCc4a.q0a4bCc4a.q0a4cCc.r0a4cCa0b.q0a4b0a8c0a.p0e8c0a.p0e8b0a.q0e8b0a.r0c8b0a.r0c8b0a.r0c8a0b.q0c8a0b.q0a7a4a7b0b.q0a"
      "Fa4c8a0a.r0aFa4cFa0a.r0aFd0a.s0d.f" },
    { 24, 32, 0, 3,
      ".g0f.q0a8f0a.e0a.i0a8a0f8a0a.c0aFa0a.h0a4a0g8a0a.b0aFa0a.g0a4bCa4a0e8a0a.b0aFa0a.g0bCa4aCa0e8a0a.c0a.h0cCa0b6a7b6a0a.m0c4a0aFa0a6aFa0a.n0eFb7bFa0a.n0c"
      "7aFd0b.o0c7d0aCb.n0a4c8cCc.m0a4aCi.m0aCb4bCf.m0aCb4a0a4aCe0a.l0a4aFa4a0a4bCc4a0b.k0a7aFa7a0b4d8b0b.j0a7aFa7a0c4a0a8d0a.k0aFa7a0a.a0e8c0a.j0a7aFa0a.c0d"
      "8b0a.j0a7aFa0a.d0c8a0b.j0a8aFa7a0a.b0f.l0aFb0a.a0a4a0b8a0b.k0a7a4bFa0aFa4a7a0c.l0a7a4b0bFa4c8a4a0a.l0a4a7a4a0bFb4c7a0a.j0a4a8a7aCa4a0cFc7a0a.j0aCa7a4a"
      "0aCa0a.b0a7b0a.l0a4c0a.d0b.m0a6aEaCa0a.t0aEa0a.z.k" },
    { 24, 30, 8, 4,
      ".d0a.h0d.j0aFa0a.e0b8d0a.i0aFb0a.c0a8a4aCa4a0b8a0a.h0aFb.c0b4aCa0a4a0c8a0a.h0aFa.c0b4b0aCa0d8a0a.g0a7aFa.b0b4a0g8a0a.h0aFb0b6a0h8a0a.h0a7aFb0bFa0g8a0a"
      ".i0a7aFb0aFa0g8a0a.j0aFaCb0a7a0e8a0a.k0a4aCc4a7a8c0b.m0a4aCd4b7a0a.n0a4bCf0a.n0a4bCc8a4aCa0a.m0b4bCb8b4aCa0a.k0c8b4a8d4b0a.j0b8e0a4a0a7b0a.j0b8e0d7b0a"
      ".j0b8c0d.a0a7b0a.k0g.a0a8a0c.k0c8b0b.a0a7a0b.m0c8b4a0b7c0a.m0b7b4a.a0a7aFa7a0a.l0a4a8a4c0a4a7a4a0a.l0a7a4cFa0a4a8a7aCa4a0a.k0a7aFc0bCa7a4a0aCa0a.l0a7b"
      "0a.b0a4c0a.n0b.c0a6aEaCa0a.t0aEa0a.z.g" },
    { 32, 29, -8, 1,
      ".t0a.z.d0a8a.f0a.v0a8a0a.f8a0a.t0a8a0b.f0a8a0a.s0a8b0a.f0a8a0a.t0a7a6a.f0a8a0a.i0b.h0aFb0a.f0a8a0a.g0bCa4a0c.f0aFb.f0a8a0a.f0aCa4a0aCa4c0a.e0aFb.f8a0a"
      ".gEb4b7b4c0f7b0aFd0c.g0a6a4a0a8a4a0aFb7a8aFd0cFg0a.h0aCa4a0b8aFb7f.a0b7cFd0a.h0b.b0aFc0e.c0a8b7b8aCa0a.m0c.i0b4bCb0a.z0a4aCd0a.x0a4dCb0a.w0d8bCb0a.v0c"
      "8d0a8a0a.v0b8d0c.v0b8d0c.w0b8b0c.y0c8b0b.z0d8b0a.z0d8a4a0a.z0b7a4bFa0a.y0a4dFa0a.x0a7a4cFa0a.y0a7aFc0a.z.a0d.d" },
    { 32, 31, 0, 0,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8bCa0aCa0g.s0a8a4bCa4aCa0b8c0a.s0a8a4a0a4a0a4a0c6a0a.t0a8a4a0cCa0a7aFa0aFa0a.h0b.i0a8a0f7aFb0a.f0c4aCa0b.h0a8a"
      "0d8a7aFb0a.e0a4cCa0a4aCa0a.g0h7b0f4c7b4bEb.f0a4bCdFg7a8aFc0a4a8a0a4a6a0a.f0a4aCeFb7e0a7aFb8a0b4aCa0b.f0a4bCb8a4b7b0f7c0a.b0b.h0a4e8b0b.f0c.m0a4f0a.x0b"
      "4d0a.x0c8b4b0a.x0d8c0b.w0e8c0a.x0e8c0a.x0e8b0a.y0d8b0a.x0e8a0b.w0a4a0c8a0b.w0aFa4a7b0c.x0aFa4c8a0a.z0aFa4d0a.z0aFb4b0a.z.a0bFb0a.z.c0b.u" },
    { 24, 32, 0, 0,
      ".k0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0jCa0a.l0j4a0a.l0jCa0a.l0j4a0a.l0j8a0a.l0l.m0c8a0b8b0b.o0h.p0aCf4a0a.n0a4aCg0a.n0a4bCg0a.m0a8a4aCd8aCaFa0a.m0a7a4aCd"
      "8a4a7aFa0a.m0a4bCc4b7aFa0a.m0b4aCc0a4a7aFa0a.m0h7aFa0a.l0c8e0a7b0a.l0b8f0c.m0b8c0a8c0a.n0b8b0c8b0a.n0j.n0b8c0e.o0b8c4c0a.o0c8b4a7b0a.o0a4d0a.q0a4e0a.q"
      "0a4bFc7a0a.p0a7b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0b8a0a8a0a8a0a.o0h8a0a.m0j8a0a.l0a8a0h8a0a.l0a4a0j.l0a8a0h8a0a.l0a4a0j.l0j8a0a.l0i8a0b.m0j.o0h.o0a4bCa4aCa4aCa0a.o0aCa4bCa4aCa4b0a.m0aFaCa4cCa4c"
      "0a.m0aFb8a4cCa4a8a0a.l0a8aFa7a0a4e0b.l0a7c0a4e0a.m0a7b8a0a4d0c.l0aFa7a0h7a0a.k0a7b0d8b0bEa0a.l0g8b0aFa0a.m0f8b0b.n0c8a0c8a0b.n0c8a0c8a0b.n0j.n0a4c0c8a"
      "0a.o0a7b4a0b8b0a.r0a4d0a.r0a4e0a.p0a7aFc4b0a.q0d7b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0j8a0a.l0j4a0a.l0j8a0a.l0j4a0a.l0l.l0l.m0j.o0h.p0a8a4e8a0a.n0a8a4a8a4e0a.n0a4a8a4a8a4e0a.m0a8a4a8a4c8a4a7a0a.m0b8a4a8a4b0a8a7b0a.m0a"
      "8b4a8a4a0a4a8a7a0a.m0b4a8a4a8a0a8a7b0a.m0h7b0a.l0c8c0c7b0a.l0c8b0f.m0d8a0c8a0a.n0g8a0b.n0j.n0g8a0b.o0e4c0a.o0c8a0a4a8b0a.o0a4d0a.q0a4e0a.q0a4b7d0a.p0a"
      "7b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0l.l0a8a0j.l0l.l0a8a0j.l0l.l0l.m0j.o0h.o0a8a4a8a4a8a4a8a0a.o0a4a8a4a8a4a8c0a.m0a4a8a4a8a4a8a4a8b0a.m0a8a7a8a4a8a4a8c0a.l0a8a7a8a0a8a"
      "4a8c0b.l0a7a8a7a0a4a8d0a.m0a8a7a8a0a8d0c.l0a7b0h7a0a.k0a7b0h7a0a.l0g8a0c.n0c8a0c8a0b.n0f8a0c.n0c8a0c8a0b.n0j.n0a4a0a4a0c8a0a.o0a8b4a0b8a0b.r0b4a0a4a0a"
      ".r0a4a0a4c0a.p0a8d4b0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0l.l0j8a0a.l0l.l0l.l0j8a0a.l0l.m0h8a0a.o0h.p0b8f0a.n0b8a0a8e0a.n0a8a0a8a0a8e0a.m0b8a0a8a0a8d0a.m0c8a0a8b0a8c0a.m0a8a0a8a0a8a0a8b7a0a"
      ".m0b8a0a8b0a8a7a8a0a.m0h8a7a0a.l0i7a8a0a.l0k.m0j.n0j.n0d8a0a8a0c.n0j.o0c8a0e.o0d8a0d.o0c4a0b.q0c4a0a4a0a.q0b4a0a8a0a8a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFb0a.m8aFb0a.j0cFb0a.jFb0f.h8aFb0b8c0a.g0aFb0e8a0a.f0a7aFa0f8a0a.e0a7aFa0a4a0d8a0a.e0a7aFa0a4aCa4a0b8a0a.e0a7aFa0aCa4aCa0b8a0a.e0a7aFa0bCa0c8a0a"
      ".e0a7aFa0b4a0b8a0a.f0a7aFa0c8b0a.g0a8aCa4a0d.i0a4bCa4c0a.h0a4bCd0a.h0a4cCc0a.h0a4cCc0a.h0a4cCc0a.i0a7aFc0b.i0c8c0b.h0c8d0a.h0c8b0a8a0a.h0c8b0a8a0b.g0c"
      "8b0a8a4a7a0a.f0c8b0b4a7a0a.f0d8a0b4a7a0a.g0c8b0a7a0a.h0d8b0a.j0d8a0a.k0b4b0a.k0a4cFa0a.i0a4cFa0a.i0a7b4a7a0a.k0a7b0a.m0b.e" },
    { 16, 37, 0, 0,
      ".l0d.k0aFc0a.k0aFb0a.l0b8a.g0fFb0a.f0a8c0bFc0a.e0a8a0eFa0b.e0a8a0f8a0a.f0a8a0d4a0a8a0b.e0a8a0b4aCa4a0a8a7a0a.e0a8a0bCa4aCa0a7b0a.e0a8a0cCa0b7b0a.f0a8a"
      "0b4a0b7b0a.g0a8a0c4a7b0a.h0c8a4b8a0a.h0a8b4d0a.h0a8b4d0a.h0a8b4d0a.h0a8b4d0a.i0a7a0d.i0c7c0b.h0d7aEa0b.f0f7aEa0b.d0hFb0b.c0a7a4a0b8a0d4a0b.c0a7a4a0a8b"
      "0c8b0b.c0a7a4b8a0c8b0b.d0a7a4b0d8b0b.e0c.a0c8a0b.j0b8b0b.i0a4a0a8a0b.i0a7a4b0c.i0a7a4c0b.j0a7a4b7b0a.j0a7d0a.k0a7b0a.m0b.g" },
    { 24, 18, 0, 0,
      ".a0k.l0a7aFd0a8e0a.k0aFc7a0g8a0a.k0bFa0i8a0b.mFb0f8a0c.l8aFb0e8a0c.l0aFb4aCa0c8a0c.l0a7aFa0a4aCa0b8a0a8a7a0a.k0a7aFbCa0b8a0b8a7a0a.l0a7aFa0d4a0a7b0a.l"
      "0a7aFb4aCc8a0f.i0a7bFaCd8a0b4bFa7a0a.i0a4aCa0a4aCa4a8c4bFa7a0a.j0b4c8a0a8b4c7a0a.k0e8a0c4c0a.l0k.n0f.s0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0d8a0a8c4aFb0a.j0i8a4aFa7b0a.h0a8e0aCa0b4b7c0a.g0a8a0e8a0aCa0b4b7b0a.g0h8a0a8a0e.g0j8a0b.k0h4aCa8a0a8a0a.j0g4aCa0a8a0a8a0b.h0aFa0e8a4a0aCa0aCa8a"
      "0aFa0a.g0aFb0e4aCa0bCa8cFa0a.g0bFa0e4a0aFaCa0a8a0aFa0a.i0a.a0eFb4a0c7a0a.k8aFe7a0b4b7a0a.k0b7d0a.a0a7b0a.n0d.c0b.h" },
    { 24, 21, 0, 3,
      ".n0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.k0j4a8a0a.j0b8a6a8a0gCa0a.h0bCa0a8a0a6a8a0d4aCa8a0a.g0a8aCa4b8a4a7b6a8a0b4a8a0a.g0a7c4a8a4a8aFa7a0aFa7a0a8a0a.g0a7aFa"
      "8a7a0b8a4a8a4c0d.g0aFc0d8c4aCc4a0a.g0aFb0a.a0d8a4a8a4aCc0a.h0b.c0b8a0a8a4a0a4aCb0a.m0b8b0c7aFb0a.n0c.b0a7aFb0a.s0a7aFb0a.s0a7aFb0a.s0aFb0a.s0aFc0a.t0a"
      "Fb0a.u0b.e" },
    { 16, 27, 0, 5,
      ".d0f.i0a8f0a.g0a8a0f8a0a.e0j8a0a.d0a4a0hCa0a.d0aCa0a6b8b6b0a4a0a.d0a4a0aFa0a6b0aFa0aCa0a.d0a4a0aFb7bFb0a4a0a.d0cFf0c.e0a8a7aFd7a8a0a.f0b8a7d8a0a.f0aCb"
      "4b8c4b0b.c0a4aCk0a.b0a7aFa4aCa0aCd4aCc0a.a0a7a0aAa0a4cCb0a4aCaFa0a.a0b2a0c8b4b0b7aFb0a.a0a7aFc0a4a8a4a0a.a0a7aFa0a.a0aFc0b8c0bFb7a0a.b0d8a0d.a0aFa7a0a"
      ".b0c8b0d.b0b.c0c8b0b8a0a.g0c8b0c.h0a4b8b0a.j0a4d0a.i0aFc4aFa0a.i0aFd0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0eFi0a.h0a8e4aFa7cFc7a0a.g0a8a0e8a4a0cFa0c.g0a8a0i.b0a.j0h8a0b.m0g8aFb0a.m0d4a8a0a7aFb0a.m0b4aCa0aCa0b7a0a.o0b4b8a7a8a0b.p0dFa0a7a0a.m0a.a0a8a4c"
      "Fa7a0a.m0a7a0b8a4d7a0a.l0a7a4b0a7a4a0b8a0a.m0a7a4a0cEa8b0b.n0a7a4a0bFa0b8a0a.p0h.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0aFa4b0e.o0f8c0a.l0b8a0a8c0d8a0a.j0h8a0aFb0b.i0j8a0aFa0b.i0j8a0aFa0b.i0b4b0f8a0aFb0a.h0b4a0aCa4a0e8a0aFb0a.g0a7a0bCa4a0aCa0d8aFa0a7a0a.f0a7a0eCa"
      "0d8a0b.a0b.f0a7a0b4a0a8a0a8d0a.k0a7a4a0a4a7a0f.l0a7a4b7aFb7a8aFa8a0a.m0a7b0a7a8b7a0b.o0h.i" },
    { 24, 21, 0, 3,
      ".d0f.q0b8a0a8c0a.o0g4a8a0a.m0i4a8a0a.l0b4a0g8a0b.k0a4a0a4a0e8a7a8a0b.j0b4a8a4a0b8b6a0a8a0aCa0b.i0b4b0a8a6a7b4a8a4a7aFb0a.i0a4a0a7aFa0a6aFa4aCa4a7bFb0a"
      ".h0d4dCb0b7bFa7a0a.g0a4aCc4d0dFc0a.g0aCc4d8b0b.a0aFb0a.g0a4aCb0a4b0a8b0a.c0b.h0a4aFb0e8a0a.m0a7aFb0a.b0c.n0a8aFb0a.s0a8a7a0b.t0bFa0a.t0aFc0a.s0aFb0a.u"
      "0b.q" },
    { 16, 27, 0, 5,
      ".f0f.i0a8f0a.g0a8a0f8a0a.e0j8a0a.d0l.d0a4a0a6b8b6b0a4a0a.d0a4a0aFa0a6b0aFa0aCa0a.d0a4a0aFb7bFb0a4a0a.d0cFf0a8a0a.e0a8a7aFd7a8a0a.g0a8a7d8a0b.e0b4b8c4b"
      "Cb0a.c0a4aCk0a.a0a4aCg0aCa4aCb0a.a0a7aFa4a0aCb4c0a8a7aFa0c8aFa0b4b8b0b7aFb0b7aFa0a.a0a4a8a4a0aFc7a0a.a0a7aFb0b8c0bFc0a.a0a7aFa0k.c0b.a0c8a0c8b0a.f0b8b"
      "0c8b0a.g0f8b0a.j0c4b0a.j0a4d0a.j0aFa4aFc0a.j0aFd0a.k0d.b" },
    { 24, 29, 0, 3,
      ".j0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b4a0aCa0e8a0c.i0a8a4aCa4bCa0b8c0a7a0a.i0a8a4a0a4a0a4a0b6a7a0aFb0a.i0a8a4a0cCa0aFa0a7aFa0bFa.i0a8a0fFd0c.j0a8a"
      "0d8aFb7c0b.k0a4aCd7c0b7a0a.k0a4aCb8a4b0b.a0a7a0a.k0a4c8b0a.c0a7a0a.k0a4dCb0a.b0a7a0a.k0a4bCc0a.c0a7a0a.k0a4b0f.a0a7a0a.l0b7aEbFa8b0b7a0a.l0a8a0bFa4a8c"
      "0a7a0a.m0f8b0a7a0a.n0e8b0a7a0a.p0f7a0a.p0a4a7b0b7a0a.p0a4c8a0a7a0a.p0aFa4dFa0a.q0aFe0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b4a0aCa0e8a0d.h0a8a4aCa4bCa0b8c.a0a7a0a.h0a8a4a0a4a0a4a0b6a7a0a.aFb0a.h0a8a4a0cCa0aFa0aFa7aFa0bFa.h0a8a0fFe0c"
      ".i0a8a0d8aFd7b0b.j0eCbFa7b0b7a0a.k0a8a4aCb4a8a0b.a0a7a0a.l0a4d0b.b0a7a0a.l0a8a4b8a4a0d7a0a.l0a8a4b8b0a8b0a7a0a.l0a8a0e8c0b.m0a7aEaFa0c8b0b.m0g8b0b.n0a"
      "8a0d8a0a7a0a.o0c7a8a0b7a0a.p0a4b8a4a0a7a0a.p0a4eFa0a.p0aFf0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".h0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.j0c8a0dCa0aCa0b8a0a.i0a7a0a8b0b4bCa4aCa0a8a0a.i0aFb0a7a6a0a4a0a4a0a4a0a8a0a.iFa0bFa7a0aFa7a0cCa0a8a0a.i0cFd7a0e8a"
      "0a.i0b7cFc0d8a0a.j0a7a0b7cCe0a.k0a7a0a.a0b4b8aCc0a.k0a7a0a.c0a8b4aCb0a.k0a7a0a.b0a4dCb0a.k0a7a0a.c0a4bCc0a.k0a7a0a.a0c4bCb4a0a.k0a7a0d8e0a.l0a7a0c8c0a"
      "8b0a.l0a7a0c8a0e.m0a7a0c8b0c.n0a7a0d8a0a.p0a7a0b7b4a0a.p0a7a0a8a4c0a.p0aFa4dFa0a.p0aFe0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.i0d8a0dCa0aCa0b8a0a.h0a7a0a.a8b0b4bCa4aCa0a8a0a.h0aFb.a0a7a6a0a4a0a4a0a4a0a8a0a.hFa0bFa7a6a0aFa7a0cCa0a8a0a.h0cFe"
      "7a0e8a0a.h0b7bFd7a0d8a0a.i0a7a0b7bFbCa0e.j0a7a0a.a0b8a7aCc4a0a.k0a7a0a.b0b4bCb0a.l0a7a0d4a8a4aCb0a.l0a7a0a8eCc0a.l0c8b0a8a0a8aCa4a0a.l0c8b0b8c0a.m0d8a"
      "0c8b0a.m0a7a0h.n0a7a0c7a0c.o0a7a0a4a8a4b0a.p0aFa4e0a.p0aFf0a.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".k0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0bCa0aCa0c8a0a.l0a8a0a4bCa4aCa0b8a0a.m0b4a0a4a0a4a0b8a0a.l0bFa7a0cCa0b8a0a.b0b.i0aFa7a0f8a0c7aFa.i0a7b0e8a0b"
      "Fa0a8a7a.h0kCa7a0a8b.c0eCk4a0a.a0b.b0aFdCk8a0a.e0aFb7d4cCg0a.f0aFa7a0e8a4bCe0a.h0b.e0a4bCe0a.o0a4cCc0a.p0a8b4c0b.p0h.o0d8c0b.n0c8d0b8a0a.l0d8c0c8a0a.l"
      "0c8c0c8b0a.k0d8a0e8b0b.j0c8b0b.a0d8b0a.h0d8b0a.c0c4a0a8a4a0a.e0h.d0a4e7a0a.c0a7a4a7c0a4a0a.c0a8a7b4b7b0a.b0a7b4f0a.c0a7e0b.c0a7dFd0a.m" },
    { 24, 30, 0, 2,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0dCa0aCa0b8a0a.k0a8a0c4bCb0b8a0a.l0a6a0b4a0a4b0b8a0a.k0aFa0aFa7a4a0bCa0b8a0a.l0aFb7a0f8a0a.l0aFb7a0e8a0a.m0a"
      "7b0g.o0cCe0a.p0a4aCe0a.q0a4aFbCa0aCa0a.m0dFd0aCa0a.l0aFg0aCb0a.l0a7b8a7b0b4bCb0a.l0e4a0f.p0d8b0b.o0c8d0c.m0c8d0b8a0a.m0c8b0d8a0a.l0c8b0d8c0a.k0j8a0a8a"
      "0a.i0d8a0b.a0e8b0c.f0d8a0b.b0f4a8a4a0a.d0g.e0a4e7a0a.c0a7a4a7c0a4a0a.c0a8b7a4b7a0b.b0a7b4f0a.c0a7e0b.c0a7dFd0a.m" },
    { 32, 28, -8, 4,
      ".k0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.t0a8a0eCa0aCa0a8a0a.s0a8b0c4bCb0a8a0a.t0a7a6a0b4a0a4b0a8a0a.s0aFa6a0aFa0a4a0bCa0a8a0a.t0aFc7a0e8a0a.t0aFc7a0d8a0a"
      ".p0f7c0i.k0cFdCb0c7a4aCg0a.i0aFd7d4d8a4bCfFa0a.h0aFa7a8a7a0g4e0c4aFc0a.h0d.g0b4f0a7aFb0a.u0a4f0a7aFa0a.v0b4c0aFb7a0a.v0d8a0a7aFb0a.u0c8d0bFa0a.t0c8d0a"
      "8a0b.t0d8b0c8a0a8a0b.r0d8a0e8d0b.p0l8a0a4a7a0a.p0d8a0a.a0d4a8a4a7a0a.o0g.c0a4a8b4a7a0a.n0a7a4a7c0a4a0a.a0a7a8a4b7a0a.n0a7b4f0a.b0a7c0a.o0a7dFd0a.l" },
    { 24, 30, 0, 2,
      ".g0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a4a0aCa0h.k0a8a4cCa0c8c0a.h0b.a0a8a4b0a4a0b8a6a8a0a.iFb0b8a4a0bCa0a7aFa0a6aFa0a.h7b0b8a0e7aFc0a.i8b0a.a0a8a0d"
      "7aFc0a.i0a7a8a0h8a7b0b.h0a7bFa7a4aCc4dCb4a0e.d0a7aFbClFd0a.d0a7c4cCf4a7dFb0a.d0c4cCe8a0e7aFa0a.g0a4cCd0a.e0b.i0a4bCd0a.p0d4bCa0a.p0a7a4b0a8b0a.p0b7a4a"
      "7a0a8b0a.n0d7aFb0a8b0a.m0dFa4a0a8d0a.l0c8a0e8b0a.i0f8b0e8b0a.g0a7a4a0c8b0a.a0e8b0a.f0a7a4a0a8c0a.c0d8b0a.f0a7a4d0a.d0d8b0a.g0a7a4a7b8a0a.b0a4a0a7c4aFa"
      "0a.g0a7d0a.b0a4fFb0a.n0a7cFe0a.b" },
    { 24, 30, 0, 2,
      ".l0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b4a0aCa0g.k0a8a4aCa4bCa0b8c0a.k0a8a4a0a4a0a4a0c6a0a.l0a8a4a0e7aFa0aFa0a.k0a8a0c7aFb0aFb0a.m0a8a0b8a7aFa0aFb0a"
      ".m0c7a8b0b7b0a.m0a4a0aFa7a0a4a0c.m0a4b7aFa0aCb0a.o0a4a7aFb0aCb0b.n0a4a7aFb0aCa0aFb0a.m0b7b0aCb0a7aFa0a.n0a4a0bCb0c.o0e8a0a.p0c7a4b0a8a0a.o0d7a4a7a0a8a"
      "0a.m0f7aFb0b.m0fFa4a0a8b0a.k0d8a0d8c0a.h0g8b0c8c0a.g0a7a4a0d8b0e8b0b.f0a7a4a0b8b0b.b0c8c0a.f0a7a4d0a.d0c8c0a.g0a7a4a7b8a0a.b0a4a0a7c4aFa0a.g0a7d0a.b0a"
      "4fFb0a.n0a7cFe0a.b" },
    { 32, 27, 0, 5,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0c4a0a4a0e.s0a8a0b4aCa4aCa0a8c0a.s0a8a0b4a0a4b0a8a0b.t0a8a0b4a0bCa0a7aFa0a.t0i7aFa0a.q0l7b0a.o0bFaCa4aCa4cCe"
      "4b0c.l0aFbCa4a8a4cChFb7a0e.g0a7b4a8a4cCc4e7bFd7aFb0a.g0d4g0f7d8aFb0a.j0a4f8a0a.e0e7aFa0a.i0a8a4a0c4a8a0a.k0b.j0c7a4b0a8a0a.w0d7a4a7a0a8a0a.u0f7aFb0a8a"
      "0a.q0iFa4a0a8c0a.n0h8b0d8c0a.m0a7a4a0b8a0a8c0a.a0c8c0a.m0a7a4a0c8a0c.b0c8b0a.n0a7a4d0a.d0c8c0a.o0a7a4a7b8a0a.b0a4a0a7c4aFa0a.o0a7d0a.b0a4fFb0a.v0a7cFe"
      "0a.j" },
    { 24, 32, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.a0a.j0a8a0dCa0aCa0b8a0aFa0a.i0a8b0b4bCa4aCa0a8a0a7a0a.j0a6a0b4a0a4a0a4a0a8a0a7a0a.i0aFa0aFa7a4a0cCa0a8a0aFa0a.j0aFb7a0f8a0aFa"
      "0a.j0aFb7a0e8a0aFa0a.k0a8b7a0f4a7a0a.l0a8aFa7b4b8a4b0a.m0a4cCd0b.n0a4b8aCd0a.n0a4b8a0a8aCb0a.n0b4a0b7aFc0a.m0a7cFe7a0a.m0a7aFb0f.o0f8c0a.m0h8b0b.l0d8a"
      "0c8c0a.k0d8b0d8b0a.k0d8a0e8c0a.j0d8a0a.a0d8b0a.j0f.a0d8b0b.j0d4a0a.a0c8c4a0a.i0d4a7a0a.a0c8b4aFa0a.i0a4c7a0a.a0d8a4aFa0a.i0a4c7a0a.b0d4aFa0a.i0a7c0a.c"
      "0a4dFa0a.j0c.d0a4cFb0a.q0a7bFb0a.s0d.c" },
    { 24, 31, 0, 1,
      ".h0g.p0a8g0a.n0a8a0g8a0a.l0a8a0eCa0aCa0a8a0a.k0a8b0c4bCb0a8a0a.l0a7a6a0b4a0a4b0a8a0a.k0aFa6a0aFa0a4a0bCa0a8a0a.l0aFc7a0e8a0a.l0aFc7a0d8a0a.m0a7c0g.k0d"
      "8aFa7b4aCd0c.f0b7bCb0a4dCg0c.b0a7bFc4a0a8a4cCfFc7a0b7aFa0f8a4bCd0c7bFb0bFb0a.e0a8a4bCb4a8a0a.a0bFb0b7a0b.e0a8a4d0b.d0b.b0b.f0a8a4dCa4a0a.o0a8eCb8a0b.m"
      "0g8b0a.m0e8a0b8c0a.l0d8a0d8b0a.k0d8b0e8b0c.h0d8a0a.a0f8b4a0a.g0d8a0a.b0gFa0a.g0d8a0a.c0fFa0a.h0d4a0a.d0dFa0a.h0dFa0a.d0a4cFa0a.h0a4cFa0a.d0a7bFa0a.i0a"
      "4cFa0a.e0c.j0a7bFa0a.t0c.l" },
    { 24, 32, 0, 0,
      ".g0g.p0a8g0a.i0c.b0a8a0g8a0a.h7aFb0b8a4a0aCa0f8a0a.gFc0b8a4cCa0c8c0a.g7aFa0a7a0a8a4b0a4a0b8a6a8a0a.h0e8a4a0bCa0a7aFa0a6aFa0a.g7a0b.a0a8a0e7aFc0g.b0a7a"
      "Fa0a.a8a0e7aFc0aFf0a.a0aFc0b8a0e7c0a7cFa7aFb0a.a0a7aFb4a0e7aFa8a4a0gFa0a.a0a7bCgFaCb4a0a.f0a.c0a4bCi4a0a.k0b4cCg0a.m0b4bCf0a.o0a4cCd0a.n0dCd4a0a.n0b7b"
      "0aCb8c0a.m0aEa7b0a8f0a.l0aEa7a0a8g0a.l0aFa7a0a8b0b8d0a.j0b4aFa0a8a0d8c0a.j0e8a0e8b0a.i0e8b0a.a0c8b0a.h0a4a0d8a0a.a0a4a0b8a0a.h0a4b0c8a0a.a0a4b0d.h0a7a"
      "4a0e.a0a7a4c0a.i0a7a4d0a.b0a7a4d0a.h0a7a4d0a.c0a7aFc0a.i0a7aFc0a.d0a7aFa7a0a.i0a7aFb7a0a.e0c.k0d.p" },
    { 32, 30, 0, 2,
      ".l0g.x0a8g0a.v0a8a0g8a0a.t0a8a4a0aCa0f8a0a.s0a8a4cCa0c8c0a.s0a8a4b0a4a0b8a6a8a0a.t0a8a4a0bCa0a7aFa0a6aFa0a.s0a8a0e7aFc0a.s0b8a0e7aFc0a.r0a4c8a0e7c0a.q"
      "0a4c8a4fCa0l.i0a4a8a4bChFj0a.i0b4aCb8aCa4cCaFf7bFb0a.j0a8a4aCc8a0c4a7e0e.k0a4bCd4a0a.a0f.o0d4d8b0a.s0e8h0a.p0e8d0d8c0a.n0a4a0c8c0g8b0a.m0a7a4a0b8c0b.c"
      "0d8b0a.l0a7a4a0e.f0d8a0a.l0a7a4c0b.h0c8b0a.k0a7aFc0a.j0c8a0a.k0a7aFb7a0a.i0a4b0c.l0d.j0a7a4c0a.z.a0a7a4c0a.z0a7aFc0a.z.a0a7aFa7a0a.z.b0c.z.p" },
    { 24, 34, 0, 0,
      ".f0b.u0a7aFa0a.b0f.l0aFa0b.a0a8f0a.k0aFb0b8a0f8a0a.j0a7aFa0k.j0a8a7a0a4a0h4a0a.i0a7aFa0a4a0hCa0a.i0aFb0a4a0a6b8b6b0a4a0a.i0aFb0cFa0aFb0aFa0a8a0a.j0aFb"
      "0bFb7bFb0c.j0aFb0a7aFf0b.l0a7a4a0a7aFd7a0a.n0a4aCb8b7a4b0a.n0a4aCh0b.l0a4aCj0a.k0a4bCe4bCaFb0a.j0b4aCd4b0a4a7aFb0a.h0b7a0a4aCc4a0a.a0a8a7aFa0a.h0a7aFa"
      "Ea0aCc4a0a.a0a7aFc0a.h0b8a0a8d0a.b0bFb0a.h0b4a8f0a.b0a7aFa0a.h0c8b0b8c0a.b0b.h0c8b0d8c0a.k0c8b0a.a0c8b0a.k0b8c0a.b0c8b0a.j0b8b0b.b0c8b0a.j0b8b0b.c0b8b"
      "0a.j0b8b0a.c0a7a4d0a.i0f.c0a7a4aFb0a.i0a4cFa0a.d0aFc0a.i0a4cFa0a.e0c.j0a4bFb0a.r0a7aFb0a.t0c.m" },
    { 32, 29, 0, 2,
      ".l0f.y0a8f0a.w0a8a0f8a0a.v0j.u0a4a0h4a0a.t0a4a0hCa0a.t0a4a0a6b8b6b0a4a0a.t0cFa0aFb0aFa0a8a0g.o0bFb7bFb0c7aFb7aFb0a.n0a7aFf0aCbFa7b0a7bFa0a.n0a7aFd7aCa"
      "4c7a0eFa0a.l0a4j0b.e0a.m0a4aCd4d0a.u0a4aCe4c0a.u0a4aFb4aCc4b0a.u0a7aFb4bCa8b4a8a0a.u7aFa7a0a8f0b.t0a7aFa0a8b0a8d0a.t0a7a0b8a0c8c0b.r0b8aFb0e8c0a.r0c7a"
      "Fa7a0e8c0a.q0c7a0c.b0c8b4a0a.p0b8a0b.e0c8a4a0a.p0c8a0a.e0a4d0a.p0a4a0a8a0a.e0a4cFa0a.o0a4d0a.e0a7aFb0a.p0a7a4c0a.f0c.r0a7aFb0a.z.b0c.r" },
    { 24, 32, 8, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.b0c.h0a8a0h8a0bFb0b.g0a8a0e4a0aCa0a8a0aFc0a.g0a8b0c4bCa4aCa8a0a8a7aFa0a.h0a7a6a0b4a0a4a0a4a8a0a7aFa0b.g0aFa6a0aFa7a4a0cCa8a0a"
      "7aFa0a.d0a.d0aFc7a0e8a7aFb0a.c0aFa0b.b0aFc7a0d8a0aFb0a.d0aFb7a0a.a0a7c0f4aCa0b.d0aFc0d4cCf0b.e0a7b0a7aFbCj0a.g0a8bFbCi0b.i0a7aFa4dCe0a.l0c8c4aCc0a.o8a"
      "4dCc0a.n0b8b4bCb0a.n0e8b0b.n0d8d0b.n0c8d0b.n0c8a0a8a0b.p0c8b0b.q0d8b0a.r0c8b0a.r0d4a0a.r0a8a7b4aFa0a.p0a4eFa0a.p0a7a4bFb0a.q0a7aFb0b.s0c.z.o" },
    { 24, 31, 0, 1,
      ".l0a.f0a.o0a8a.f8a0a.m0a8a0a.f0a8a0a.l0a8a0a.fCa0a8a0a.k0a8a0a.f4aCa8a0a.l0a6a.f0a4a8a0a.k0aFa0a.f0aCa8a0a.l0aFa.f0b8a0a.k0bFa.a0d.a0a8a0a.e0i7a0aFd0c"
      ".e0a7aFg0cFg0a.c0a7aFd7e0c7cFd0a.c0cFa0g.b0a8b7b8aCa0a.f0a.j0b4bCb0a.r0a4aCd0a.p0a4dCb0a.o0c8c4aCa0a.n0c8d0a8a0a.n0b8c0d.n0c8b0d.o0c8b0b.q0g.r0d8b0a.r"
      "0d8a4a0a.r0b7a4bFa0a.q0a4dFa0a.p0a7a4cFa0a.q0a7aFc0a.s0d.z.z" },
    { 32, 32, -8, 0,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.o0b.b0a8bCa0aCa0g.b0a.k0aFb0a.a0a8a4bCa4aCa0b8c0a.a0aFa0a.j0aFb0a.a0a8a4a0a4a0a4a0c6a0a.b0aFa0a.j0aFb0a.a0a8a4a0c"
      "Ca0a7aFa0aFa0a.a0aFa0a.j0a7aFa0a.a0a8a0f7aFb0a.c0a.l0a8aFa0a.a0a8a0d8a7aFb0a.p0a7aFb0a.a0f7c0a.q0a7aFb0c8b4b0c.s0a7aFcCb4bCd0a.s0a7aFbCi.t0b7a4cCf.v0d"
      "4aCe0a.w0a4bCf0a.w0a4bCd8a0a.w0a7a0c8c0a.w0aEaFa4a0b8c0a.w0aFa0d8b0a.x0f8b0a.z0c8b0a.z0c8b0a.z0c8a0b.y0c8a0b.y0a7a4a7b0b.y0aFa4c8a0a.z0aFa4cFa0a.z0aFd"
      "0a.z.a0d.z.k" },
    { 32, 32, 8, 0,
      ".i0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8bCa0aCa0g.s0a8a4bCa4aCa0b8c0a.s0a8a4a0a4a0a4a0c6a0a.t0a8a4a0cCa0a7aFa0aFa0a.s0a8a0f7aFb0a.u0a8a0d8a7aFb0a.u0h"
      "7b0k.j0a4bCgFl0a.i0a4aCgFd7fFb0a.i0a4bCb8aCa4c7d0h.j0a4bCb4a8b0g.p0a4h0a.v0a4g0a.w0a8a4e0a.x0b7a0e.x0bEaFa4a8b0b.x0bFa0a8d0a.w0a8a0c8d0a.v0b8a0c8c0a.v"
      "0g8b0a.v0a4a0d8b0a.x0b4a0a8b0a.y0a4c7a0a.z0a7a4d0a.z0aFa4bFb0a.z0aFd0a.z.a0d.z.z" },
    { 24, 32, 0, 0,
      ".h0f.q0a8f0a.l0b.a0a8a0f8a0a.j0aFb0b4a0g8a0a.h0aFc0a4bCa4a0e8a0a.b0a.e0a7aFa0cCa4aCa0e8a0a.a0aFa0a.e0b7a0cCa0d6a7a0a.b0aFa0a.e0a7aFa0c4a0b7aFa0a6a.c0a"
      "Fa0a.f7aFb0eFd0a.c0a.g0a7aFa0d7aFc0a.l0a7aFb0d7c0a.m0a7aFb8b4b0c.n0a7aFaCa4bCd0a.m0a7aCi0a.m0a4cCf0a.n0c4aCe0a.o0a4bCf0a.o0a4bCd8a0a.o0a7a0c8c0a.o0aEa"
      "Fa4a0b8c0a.o0aFa0d8b0a.p0a.a0c8c0a.r0c8b0a.r0c8b0a.r0c8a0b.q0c8a0b.q0a7a4a7b0b.q0aFa4c8a0a.r0aFa4cFa0a.r0aFd0a.s0d.z.c" },
    { 24, 29, 0, 3,
      ".g0f.q0a8f0a.e0a.i0a8a0f8a0a.c0aFa0a.g0b4a0g8a0a.b0aFa0a.g0a4bCa4a0e8a0a.b0aFa0a.g0bCa4aCa0e8a0a.c0a.h0cCa0d6a7a0a.m0c4a0b7aFa0a6a.o0eFd0a.o0c7aFc0b.o"
      "0d7c0bCa.n0a4c0dCb.m0a4aCi.m0aCb4bCg0a.k0a7aFa4a0a4aCf0a.k0a7aFb0b4aCd8b0a.j0a7aFb0b4d0a8c0a.i0a7aFb0c7a0d8b0a.j0a7aFa0a.a0aEaFa4a0c8b0a.i0a7aFa0a.b0a"
      "Fa0d8b0a.i0a7b0a.d8a0c8a0a.j0a7aFb0a.b0f.l0aFb0a.a0e8a0a.l0a7aFa0b7a4a7b0b.m0a7a0a.a0aFa4c8a0a.n0a.c0aFa4cFa0a.r0aFd0a.s0d.z.d" },
    { 24, 32, 8, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.b0c.h0j8a0bFb0b.g0f4aCa4a0b8a0aFc0a.g0e4aCa0a4a0b8a0a8a7aFa0a.h0a6a0b4b0aCa0b8a0a7aFa0b.h0bFa0a4a0e8a0a7aFa0a.d0a.d0aFc0f8a7a"
      "Fb0a.c0aFa0b.c0aFa7b0fFb0a.d0aFb7a0a.b0a7c0eCb0b.d0aFc0d4bCg0b.e0a7b0a7aFbCj0a.g0a8bFbCi0b.i0a7aFa4dCe0a.l0c8c4aCc0a.o8a4dCc0a.n0b8b4bCb0a.n0e8c0a.n0d"
      "8e0a.n0c8d0b.n0c8a0a8a0b.p0c8b0b.q0c8c0a.r0b8c0a.r0c8a4a0a.r0a8a7b4aFa0a.p0a4eFa0a.p0a7a4bFb0a.q0a7aFb0b.s0c.z.o" },
    { 24, 29, 8, 3,
      ".k0f.k0a.e0a8f0a.i0aFa0a.c0a8a0f8a0a.h0aFb0a.a0j8a0a.g0aFb0a.a0f4aCa4a0b8a0a.g0aFa0a.a0e4aCa0a4a0b8a0a.g0a7aFa0a.a0a6a0b4b0aCa0b8a0a.g0a7aFb0cFa0a4a0e"
      "8a0a.g0bFc0aFc0f8a0a.h0a7aFaCb0aFa7b0f.i0a4aCe7b0e.k0a4aCf4c0a.l0a4bCh4a0a.l0a4aCc4dCb0a.l0a4aCa4d8a4aCb0a.l0a4e8b4aCaFa0a.j0d4b8c0a7aFb0a.i0c8d0dFc0a"
      ".h0c8e0b.a0aFb0a.i0c8c0c.b0a7aFa0a.j0c8a0c.c0a7aFa0a.k0b8c0a.b0a7aFb0a.k0d4a0a.b0a7aFa0a.l0a8a7b4aFa0a.a0a7aFa0a.k0a4eFa0a.b0aFa0a.k0a7a4bFb0a.d0a.l0a"
      "7aFb0b.s0c.z.n" },
    // ---- skin 4: dog ----
    { 24, 32, 0, 0,
      ".g0b.e0c.l0b3a1a0e1a3b0a.j0a1a3c0a3e0a3b0a.i0a3a0b3bFa0a3aFa0a.a0b.k0a.b0a3aFa0a3aFa0b.o0a3h0b.m0a3g0b8a0a.l0a3c0a3c0d.l0a1a3c0b3d0a.m0a3e0d.n0a8a3a0b"
      "3d0a.n0a2cAa0d.n0a2bAd2a0a.o0a2aAf0a.n0a2aAa2aAa0aAc0a.n0a2bAa0a2aAc0a.n0a2aAb0a2aAc0a.n0a2aAa0a8a2a0d.n0a2bAa2a0aBa0aBa0a.n0a2bAb2a0c3a0a.n0a2b3b2aAb"
      "0a3a0a.n0a3d0aAa0aFa0a.n0bFa8aFa0aAa0b.o0a2a0aAa0bAa0a.p0a2bAb0aAa0a.p0a2aAc0aAa0a.p0a2bAb0aAa0b.o0a2aAc0b3a1a0c.l0a2bAa0b3d7b0a.l0b3b1a0b3b.aFa0a.k0a"
      "3f7b0a.n0a1a3e.aFa0a.f" },
    { 24, 30, 0, 1,
      ".l0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.o0d3e0a.p0a1a0a3bFa0a3a0a.n0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3j0c.j0a3e0c3d0a.k0a1a3f0d.l0f3e0a.l0a2cAa2a0e.l0a2bAb2aAa2a"
      "0a.o0a2aAf0a.n0a2aAa2a0a2aAc0a.n0a2bAa0a2aAc0a.n0a2aAa2a0bAb0a3a0a.m0a2bAa2aAa0c3a0a.m0b2c3c0b.n0d2a3c0a.o0a2a0a2a0aFa7aFa0b.n0b2a0a2a0cAb0a.l0a1a3a0a"
      "2bAe0a.l0a3b8a2aAa2aAc0a.m0a3c8a2aAb0b.l0c1a3b0d.m0a1a3a8a0a3c0a.o0a3c0bFa3a0a.o0a1a3b0aFa7a0a.q0a1a3b0bFa0a.j" },
    { 24, 30, 0, 2,
      ".k0f.q0a1a3b0a1a3a0a.o0a1a3d0a3a0b.o0c3b0a3c0a.o0a1a0a3bFa0a3aFa0a.n0a1a3cFa0a3aFa0c.k0a1a3h0a8a0a.k0a1a3h0b3a.k0a1a3d0b3d0a.l0a1a3e0d.l0f3e0a.j0b2aAa"
      "2aAb2a0e.i0b2bAa2aAe0c.i0a2aAa2aAa2aAf3c0a.h0a2bAa8a0aAfFa8a3a0a.h0a2aAa0a8a2bAd0a8bFa0a.h0a2a0fAc0a8a0b.j0a3cBa0g.l0aFa8aFa0cBb0b.n0c2a0e.k0e2dAb0b.j"
      "0a1a3a1a2b0a2bAa2aAc0a.i0a3c2b0b2bAa2aAc0a.h0a1a3b0a2b0b2bAd0a.i0a3c0b.b0a2bAc0a.j0a3b1a0a.b0a2aAc0a.j0aFa7a3a0a.c0a2bAb0a.k0c.d0a1a3b1a0c.o0a3f7b0a.n"
      "0a1a3e0aFa0a.d" },
    { 24, 32, 0, 0,
      ".i0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.p0a1a0a3bFa0a3a0a.n0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3j0c.j0a3e0c3d0a.k0a1a3f0d.l0f3e0a.k0a2cAa2a0f.k0a2bAe0a.o0a"
      "2aAf0a.n0a2bAa0aAd0a.n0a2aAa2a0aAc0a.o0a2bAa0aAc0a.o0a2aAa2a8a0bAa0a.o0a2bAb0d.p0a2c3c0a.o0d2a3c0a.o0a2b0bFa7aFa0a.p0b2b0cAa0a.l0d2bAa2aAc0a.k0a1b0b2c"
      "Ac0a.l0a1a3a0a2bAc0b.n0a1a2bAa2aAa0a.o0a1a3a2cAa0a.p0a3cAa2a0a.q0a1a3c0a7a0a.q0a3dFb0a.q0a1a3b0aFa0a.m" },
    { 24, 29, 0, 2,
      ".i0e.r0a1a0a1a3b0a.r0a1a3d0b.p0d3d0a.o0a1a3a1a0a3bFa0a.n0a1a3fFa0d.k0a1a3j0b.j0a1a3j0b.j0a1a3e0b3d0a.k0a1a3f0d.j0h1a3c0a.i0b8a2b8b2aAa2a0eFa0a.f0a8a2h"
      "Ab2a0aAa3b0a.f0a8a2a0b2dAa2aAb0a2aAa3aFa0a.f0a8a2a0a8a2dAa2aAa2aAa2a0b.h0c8a2c0a2e0a.k0d2bAa0e.m0aBb0d.q0dBb0a.q0a2b0d.q0a2bAb8a2a0a.m0c2bAa2a0a2aAb0a"
      ".k0a1a2eAa0a2bAb0a.i0a1a3a2bAa2aAb2bAc0a.i0a3cAa2aAa0b2cAb0a.i0a1a3c0b.a0a2bAa2aAa0b.i0a3c0a.b0a1a8cAa1a3a0a.i0aFa7a0a.b0a3g7a0a.i0b.d1a3e.aFa0a.c" },
    { 24, 31, 0, 0,
      ".f0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.p0a1a0a3bFa0a3a0a.n0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3j0f.g0a3e0c3d0aAa3b0a.g0a1a3f0dAa2a3c0a.d0b2d8a0a1a3d0cFa8a"
      "Fa0a.c0a2bAa2aAc2a0e.c0c.c0a2bAa2aAg2a0a.j0a2aAa2a0a2aAg0a.i0a2aAa2a0a.a2aAg0a.i0a2bAa8a.a0a2aAb0e.i0a2aAa2b0gBb0b.i0a2aAa3b0bBb0dAb0a.h0a3b8aFa0dAf0a"
      ".h0aFa8a0b2bAa2aAg0a.h0b.a0a2bAc0a2aAd0a.j0a2bAd0b2aAc0a.i0b2aAa2aAb0a.a0aAd0a.h0a1a2aAa2aAb0a.a0a1a2aAb0a.h0a1a3a2bAb0a.a0a1a3a2aAb0a.h0a3b2aAa2aAa0a"
      ".a0a3d0a.i0a3c1a0b.b0a1a3d0a.h0a1a3d0a.c0a1a3bFa0a.i0a1a3b7a0a.d0bFa7a0a.j0bFa0a.g0b.m0a.r" },
    { 24, 31, 0, 0,
      ".f0b.e0c.l0b3a1a0e1a3b0a.j0a1a3c0a3e0a3b0a.i0a3a0b3bFa0a3aFa0d.k0a.b0a3aFa0a3aFa0a3a0a.o0a3g0a.o0a3h0a.n0a3e0b8a3a0a.m0a1a3a0a3b0c3a0a.j0c1a0a3b0a3d0a"
      ".j0a2aAc8a1a3b0dAa0b.f0b2aAa2aAa2aAb8a0a3c0a2aAb0a.d0a2aAb2cAa2aAc0d2b3b0a.c0a3cFa0a2bAf2a0c3c0a.b0a3bFa0a.a0a2bAf0a.a0aFa0aFa0a.b0aFa0b.c0cAe0a.b0a.a"
      "0a.d0a.d0bBb0f.n0gBb0b.l0a2aAa2aAa0eAa0a.l0a2bAh0a.i0c2bAd0a2aAd0a.g0a1a2cAa2aAb0a.a0a2aAc0a.f0a1a3a2bAa2aAb0a.b0a2aAc0a.f0a3b2aAa2aAa0b.c0aAa2aAb0a.f"
      "0a3c2aAa0a.d0a1a2aAb0a.g0a1a3b1a3a0a.c0a1a3a2c0a.h0a3d0a.c0a3c2a0a.i0a1a7b3a0a.c0a3d0a.j0b7a0a.d0a1a3c0a.j0aFa0a.f0a1a3aFa0a.k0a.h0aFa7a0a.h" },
    { 24, 31, 0, 0,
      ".f0d.e0d.j0a1a3b1a0e1a3c0a.i0a3a0a3b0a3e0a3a0a.k0a.a0a3bFb3aFb0b.o0a3aFa0a3aFa0a3a0a.o0a3g0a.o0a3h0a.n0a3e0b8a3a0a.i0c.a0a1a3a0a3b0c3a0a.f0c2aAb0c3b0a"
      "3d0a.f0a3c0a2aAc0a1a3b0e.e0a3bFa3a0a2bAa2aAb8a0a3c0aAa0a.d0aFa0e2bAe0cAa2aAa0a.d0a.e0a2bAf2bAb0a.k0cAe0a2bAb0a.j0aBb0g2b3b0a.h0fBb0a.b0aFa3c0a.f0a2bAb"
      "0dAa0a.b0cFa0a.e0a2bAa2aAg0a.d0a.e0b2aAa2aAb2cAd0a.h0a1a2cAc0a2cAc0a.g0a1a3a2bAa2aAa0a.a0b2bAb0a.g0a3c2bAa0a.d0a2bAb0a.f0a3c1a0b.e0a2aAa2aAa0a.f0a1a3c"
      "0a.g0a2aAb0a.g0a1a3b0a.f0a1a3a2aAa0a.h0aFa7a0a.f0a3c1a0a.g0aFa7a0a.g0a3d0a.h0b.h0a1a3c0a.s0a1a3aFa7a0a.s0cFa0a.c" },
    { 24, 32, 0, 0,
      ".g0c.e0b.m0a1a3b0e1a3a0b.j0a3b0a3e0a3c1a0a.j0b.a0aFa3a0aFa3b0b3a0a.l0bFa3a0aFa3a0a.b0a.k0b3h0a.l0a8a0b3g0a.l0d3c0a3c0a.l0a3d0b3d0a.m0d3e0a.n0a3d0b3a8a"
      "0a.o0d2aAc0a.p0a2bAa2aAa2aAa0a.o0a2eAb0a.o0a2c0a2bAb0a.n0a2d0a2bAa0a.n0a2d0a2aAb0a.n0d2a8a0a2aAa0a.n0aBa0aBa0a2bAb0a.m0a3a0c2bAa2aAa0a.l0a3a0a2c3b2aAa"
      "0a.m0aFa0a2a0a3d0a.o0b2a0aFa8aFa0b.p0a2a0b2a0aAa0a.p0a2a0a2aAc0a.p0a2a0a2bAb0a.o0b2a0a2aAa2aAa0a.l0c1a3a0b2bAb0a.k0a7b3d0b2bAa0a.k0aFa.a3b0b1a3b0b.o0a"
      "7b3f0a.n0aFa.a3e1a0a.h" },
    { 24, 30, 0, 1,
      ".g0a.a0c.r0a1a0a1a3b0a.p0c1a3d0a.n0a1a3d0d.m0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.j0c3j0a.j0a1a3c0c3e0a.k0d3g0a.l0a1a3d0f.m0e2bAc0a.p0a2bAa2aAa2a"
      "Aa0a.o0a2cAa2aAb0a.o0a2d0a2aAb0a.n0a2d0a2aAb0a.m0a3a0a2b0b2aAb0a.m0a3a0c2bAc0a.n0b3cAa2aAa0b.o0a3c2a0d.n0bFa7aFa0a2aAb0a.m0a2b0cAa0a2a0b.m0a2dAa2aAa0a"
      "3a1a0a.m0a2dAa2a8a3b0a.n0b2c8a3c0a.p0d3b1a0c.p0a3c0a8a3a1a0a.o0a3aFa0b3c0a.p0a7aFa0a3b1a0a.o0aFa0b3b1a0a.f" },
    { 24, 30, 0, 2,
      ".f0b.a0c.q0a1a3a0a1a3b0a.p0a3a0a3e0a.n0a1a3d0c.n0aFa3a0aFa3a0a3a0a.m0cFa3a0aFa3d0a.l0a8a0a3i0a.k1a0b3i0a.k0a1a3c0b3e0a.l0d3f0a.m0a1a3d0f.m0e2aAe0b.l0c"
      "2cAa2aAa2aAb0b.i0a3c2fAa2aAa2aAa0a.h0a3a8aFa2eAa0a8a2aAb0a.h0aFa8b0a2eAa8a0a2aAa0a.i0b8a0a2c0fAa0a.k0gBa3c0a.m0bBb0cFa8aFa0a.n0e2a0c.o0b2cAa2aAa0e.j0a"
      "2dAa2aAa0a2aAa1a3a1a0a.h0a2dAc0bAa2a3c0a.h0a2cAa2aAa0b2b0a3b1a0a.h0a2dAa0a.b0b3c0a.j0a2bAb0a.b0a1a3b0a.k0a2cAa0a.c0a3a7aFa0a.h0c1a3b1a0a.d0c.h0a7b3f0a"
      ".n0aFa0a3e1a0a.j" },
    { 24, 32, 0, 0,
      ".j0a.a0c.r0a1a0a1a3b0a.p0c1a3d0a.n0a1a3d0c.n0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.j0c3j0a.j0a1a3c0c3e0a.k0d3g0a.l0a1a3d0f.m0f2bAc0a.p0a2dAa2aAa0a"
      ".o0a2cAa2aAb0a.o0a2d0a2aAb0a.o0a2c0aAa2aAa0a.o0a2c0a2aAb0a.o0a2a0b8aAa2aAa0a.o0d2bAb0a.o0a3c2aAb0a.p0a3cAa0d.o0aFa7aFa0b2aAa0a.n0a2a0cAb0b.o0a2eAb0d.m"
      "0a2eAa0b1b0a.m0b2bAa2aAa0a3a1a0a.o0a2bAa2aAa1a0a.q0a2bAa2a3a1a0a.q0a2b3c0a.p0a7a0a3c1a0a.o0aFb3d0a.p0aFa0a3b1a0a.d" },
    { 24, 29, 0, 2,
      ".j0e.r0a1a3b0a3a0a.o0b1a3d0a.o0a1a3c0d.o0aFa3b0a3c0a.m0cFa3g0a.j0b1a3j0a.j0b3k0a.j0a1a3c0b3f0a.k0d3g0a.m0a1a3c0h.i0aFa0e2bAa2aAd0b.g0a3b8a0a8a2bAa2aAc"
      "2aAc0a.e0aFa3a8a2a0a2dAd0bAb0a.f0b8a2dAb2aAc0a2aAa0a.i0a8a2bAb0aAc2a0c.k0e2bAa0d.p0dBb0a.q0aBb0d.q0d2aAa0a.p0a8a2cAb0a.o0a8a2aAa0a2bAb0c.k0a8a2c0a2aAa"
      "2aAc1a0a.j0a8a2bAa2cAa2aAb3a1a0a.i0a8a2cAa0b2aAa2a3c0a.h0b2cAa2a0a.a0b3c1a0a.g0a3a1a8a2c1a0a.b0a3c0a.g0a7a3g0a.b0a7aFa0a.h0aFa.a3e1a.d0b.f" },
    { 24, 31, 0, 0,
      ".m0a.a0c.r0a3a0a1a3b0a.p0c1a3d0a.n0a1a3d0c.n0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.g0f3j0a.f0a3b2a0a1a3c0c3e0a.e0a3c2b0d3g0a.f0aFa8aFa0c1a3d0a8a2a"
      "Ac0b.e0c.c0e2bAf0a.k0a2dAa2aAb2bAb0a.j0a2eAb2a0a2aAb0a.j0a2fAa2a.a0a2aAb0a.i0e2aAa2a0a.a2aAa2aAa0a.h0bBb0g2bAb0a.g0a2b0dBb0b3bAa2a0a.h0a2f0dFa8a3b0a.g"
      "0a2dAa2cAa2aAa0b8aFa0a.g0a2cAb0a2cAb0a.a0b.h0a2bAa2a0b2bAa2aAb0a.j0a2cAa0a.a0a2bAa2aAa0b.j0a2aAb1a0a.a0a2bAc1a0a.i0a2bAa3a1a0a.a0a2bAb3a1a0a.i0a3d0a.a"
      "0a2cAa3b0a.h0a3d1a0a.b0b1a3c0a.h0aFa3b1a0a.c0a3d1a0a.h0a7aFa0b.d0a7a3b1a0a.j0b.g0aFa0b.u0a.e" },
    { 24, 31, 0, 0,
      ".h0c.e0b.m0a1a3b0e1a3a0b.j0a3b0a3e0a3c1a0a.j0dFa3a0aFa3b0b3a0a.k0a1a0aFa3a0aFa3a0a.b0a.l0a3g0a.n0a3h0a.m0a3a8a0b3e0a.m0a3a0c3b0a3b0a.n0a1a3c0a3b0a3a0c"
      ".i0b2a0d3b1a8a2bAb0a.g0a2c0a1a3b0a8aAa2aAa2bAb0b.d0a3b2b0d2cAc2cAb0a.b0a3c0c2eAa2aAa2a0aFa3c0a.b0aFa0aFa0a.a0a2dAa2aAb0a.a0aFa3b0a.c0a.a0a.b0a2e0c.c0b"
      "Fa0a.h0fBb0b.d0a.h0bBb0g.m0a2a0eAa2aAb0a.l0a2gAa2aAa0a.k0a2dAa0a2aAa2aAc0c.h0a2cAa0a.a0a2aAa2aAd1a0a.g0a2bAb0a.b0a2cAa2aAa3a1a0a.f0a2cAa0a.c0b2bAa2a3b"
      "0a.g0a2aAb1a0a.d0a2b3c0a.g0a2bAa3a1a0a.c0a3a1a3b1a0a.h0a2a3c0a.c0a3d0a.i0a3d0a.c0a3a7b1a0a.i0a3c1a0a.d0a7a0b.j0aFa3a1a0a.f0aFa0a.j0a7aFa0a.h0a.c" },
    { 24, 31, 0, 0,
      ".e0d.e0d.j0a3a1a3b0e1a3b1a0a.j0a3a0a3e0a3b0a3a0a.k0bFb3aFb3b0a.a0a.l0a1a0aFa3a0aFa3a0a.o0a3g0a.n0a3h0a.m0a3a8a0b3e0a.m0a3a0c3b0a3b0a.a0c.j0a1a3c0a3b0c"
      "Ac0c.g0e3c0aAd0a3c0a.e0a2a0a1a3b0a8a2aAa2aAa2b0a3aFa3b0a.c0a2c0c2bAc2b0eFa0a.c0a2iAa2b0a.e0a.c0a2d0a2dAa0c.i0a3b2b0gBb0a.h0a3cFa0a.b0aBb0f.g0aFa0c.b0a"
      "2a0d2bAb0a.g0a.d0a2gAa2aAb0a.j0a2cAa2eAc0b.i0a2bAa2aAa2a0a2aAa2aAc1a0a.h0a2aAa2aAa0b.a0a2aAa2aAb3a1a0a.f0a2cAa0a.d0a2c3c0a.f0a2bAb0a.e0b1a3c0a.f0a2bAa"
      "0a.g0a3c1a0a.f0a2b3a1a0a.f0a3b1a0a.g0a1a3c0a.f0a7aFa0a.h0a3d0a.g0a7aFa0a.g0a3c1a0a.h0b.g0a7aFa3a1a0a.r0aFa0c.p" },
    { 24, 30, 0, 2,
      ".z.d0b.b0e.b0c.h0b3a1a0b3a0b8a3a0b3a1a3a0a.f0a1a3c0a3aFa0cFa3a0a3d0a.e0a3a0b3a0a3g0a3a0b1a0a.f0a.b0a3c0c3c0a.b0a.j0a3b0a3c0a3b0a.n0a3g0a.o0a3g0a.o0b1a"
      "3d0b.n0a2aAb2dAb0a.l0a2aAj0a.j0a2aAb2aAe2aAb0a.j0a2aAa8a2aAe8a2aAb0a.h0a2aAb8a2aAe8a2aAb0a.h0a2bAa0a2bAd0a2aAb0a.h0a2aAa8a0h2aAb0a.h0a2b0a8aBb0bBb0a2b"
      "Aa0a.h0a2a8a3b0fAa3c0a.h0a2a3c0a2cAcFa3aFa0a.i0aFa3aFa0a2aAa0a2aAb0c.k0b2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.n0a2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.n0a2bAb0a"
      "2aAb0a.n0a2aAa2aAa0a2bAa0a.k0c1a3d8a3d0a.i0a7bFa3e8a3b7b3a0a.h0aFa0a1a3d1a8a1a3a1aFa3a0a.e" },
    { 24, 32, 0, 0,
      ".f0c.a0e.a0d.h0b3a1a3a0a3e0a3b1a3a0a.f0a1a3p0a.e0a3a0b3bFa0aFa3aFa0aFa3b0b1a0a.f0a.b0a3aFa0aFa3aFa0aFa3b0a.a0a.j0a3i0a.m0a3i0a.n0a3b0b8a3c0a.n0a3b0c3a"
      "0a3a0a.n0a3a0a3c0a3a0a.p0a3a0c3a0b.o0a8a0a3c0a2a0a.n0a2aAb0c2aAb0a.l0a2aAj0a.j0a2aAb2aAe2aAb0a.j0a2aAa8a2aAe8a2aAb0a.h0a2aAb8a2aAe8a2aAb0a.h0a2bAa0a2b"
      "Ad0a2aAb0a.h0a2aAa8a0h2aAb0a.h0a2b0a8aBb0bBb0a2bAa0a.h0a2a8a3b0fAa3c0a.h0a2a3c0a2cAcFa3aFa0a.i0aFa3aFa0a2aAa0a2aAb0c.k0b2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa"
      "0a.n0a2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.n0a2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.k0c1a3d8a3d0a.i0a7bFa3e8a3b7b3a0a.h0aFa0a1a3d1a8a1a3a1aFa3a0a.e" },
    { 24, 32, 0, 0,
      ".f0h.a0c.k0a1a3a1a0a3d0a1a3b0a.i0a3k0a1a0a.i0a3a0a3c0aFb3a0aFa0b.j0b.a0a3b0aFb3a0aFa0a.n0a3h0a.n0a3f0b8a0a.m0a1a3b0a3b0d.h0c.c0a3b4a0a3d0a.b0a.d0a3bFa"
      "0a.b0a3b4b0e.a0aFa0a.b0aFa3d0a.b0a1a3a4c3a0a.a0a3c0a.b0b3b2a0c8a0b3c0a.b0a3cFa0a.c0a2aAa2aAa2aAa2aAa0c2a0bAb3a0b.d0a2bAa2aAg2aAa2aAa2a0a.g0a2eAf2aAa2a"
      "Aa0a.h0b2a8a2aAe8a2c0a.k0a2bAe2a0c.l0a2cAd2a0a.n0j.n0bBb0bBb0b.n0a2a0fAa0a.n0a2eAc0a.n0a2cAa0a2aAb0a.n0a2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.n0a2bAb0a2aAb"
      "0a.n0a2aAa2aAa0a2bAa0a.n0a2bAb0a2aAb0a.n0a2aAa2aAa0a2bAa0a.k0c1a3d8a3d0a.i0a7bFa3e8a3b7b3a0a.h0aFa0a1a3d1a8a1a3a1aFa3a0a.e" },
    { 24, 20, 0, 12,
      ".e0c.a0e.a0d.h0b3a1a3a0a3e0a3b1a3a0a.f0a1a3p0a.e0a3a0b3bFa0aFa3aFa0aFa3b0b1a0a.f0a.a0cFa0aFa3aFa0aFa3b0a.a0a.h0a3bFa0a3g0a.i0b8a3c0a3g0b.g0a2a0a3c7a0a"
      "3a0b8a3c0aAa0c.d0a2bAa0c3b0c3a0a3a0a2aAa0a3a0a.c0a2d0b3a0a3c0a3a0b2a0aFa3b0a.c0c8b2a0a3a0c3a8a2b0b3c0a.e0b8c0e2a8c0a7a3a0a.e0a2dAa8d2dAa0c.e0a2bAa2aAa"
      "2b8b2bAa2aAa2aAa0a.e0a2bAc2a0d2eAc0a.d0a2aAa2aAa2b0a.c0c2aAa2aAc0a.c0a2bAa2aAa0a.f0a2e0b.c0a1a3d1a0a.f0a8a1a3c0a.b0a1a7aFa3d0a.f0a8a3b7b3a0a.a0a1aFa1a"
      "3c1a0a.f0a8a1a3a0aFa1a0a.a" },
    { 24, 28, 0, 4,
      ".h0c.e0b.m0a1a3b0e1a3a0b.j0a3b0a3e0a3c1a0a.j0cFb3aFb3b0b3a0a.k0a1aFa0a3aFa0a3a0a.b0a.l0a3g0a.n0a3h0a.m0a3a8a0b3e0a.m0a3a0c3b0a3b0a.j0e1a3c0a3c0a.i0a3d"
      "0e3a0a3a8aAa0a.g0a3b0a3a0a2a0a1a3b0a8a1aAc0a.f0aFa0bFa0b2a0c2aAa2aAa2aAa0a.g0a.b0a.b0a2cAa2cAa2aAa0b.l0a2e0a2a3d0a.l0g3a0a3c0a.j0bBb0aBb0aFa0bFa0aFa0a"
      ".h0a2b0eAb0a.a0a.a0a.h0a2d0a2bAa2aAa0a.l0a2c0b2cAb0a.l0a2d0a2bAa2aAb0a.l0b2bAa0a2bAc0a.m0a2b0b2cAb0a.k0b1a3d0a2aAa2aAa0a.j0a7aFa3d1a0a2bAb1a0a.i0aFa0a"
      ".e0a1a3d0a.j0a.f0a3e0a.r0a7aFa3a1a0a.c" },
    { 32, 24, 0, 1,
      ".i0c.a0e.a0d.p0b3a1a3a0a3e0a3b1a3a0a.n0a1a3dFc3aFc3e0a.m0a3a0b3aFa0a8aFa3aFa0a8aFa3a0b1a0a.n0a.b0aFa0bFa3aFa0bFa3a0a.a0a.r0a1aFb1a3a1aFb1a0a.d0a.j0a.a"
      "0a.c0a1c3c1b3a0a.a0aFa0aFa0b.g0aFa0aFa0a.c0a3b0b8a3c0a.a0a3dFa0a.f0a3c0b.b0a3b0c3b0a.a0aAa3d0a.f0aFa3cAb0c1a3f0bAb1a3cFa0a.f0a3b1a2aAb2a0b3a0c3a0bAa2b"
      "Aa1a0c.h0c2bAc2a0a3a0a3a0aAa2d0b.o0a2a8a2c0c2d.g0b.l0a8a2a8a2d0c.f0a7aFa0a.d0b.d0c8a0aBa0bBaAc0b.c0a3a7a0a.d0a7aFa0a.b0aAd8a0bAa2aAa2aAc0a.a0a1a3b0a.e"
      "0a7a3a0bAc2aAa2aAa2bAa2aAa2aAa2aAa0a3b8a3a0a.e0a3c1a0aAa2aAa2aAa2e0a2bAa3a1a3a8b0a.f0a8c3b1aAa2a0a2d0d2b3b8c0a.g0a8c3b1a0a.a0d.d0b3b8b1a0a.g0a1a8c3b0a"
      ".k0a1a3b0a.i0a8c3a1a0a.l0c.k0a1a8a3a0a.z.b0c.v" },
    { 24, 25, 0, 7,
      ".c0c.a0e.a0d.h0b3a1a3a0a3e0a3b1a3a0a.f0a1a3dFc3aFc3e0a.e0a3a0b3aFa0a8aFa3aFa0a8aFa0c1a0a.f0a.b0aFa0bFa3aFa0bFa0a.b0a.j0a1aFb1a3a1aFb1a0a.m0a1c3c1b3a0a"
      ".n0a3b0b8a3c0a.n0a3b0c3b0a.n0b1a3f0a.m0a2b0a3a0c3a0a2a0a.l0a2b8a0a3a0a3a0b2b0a.k0a2bAa2a0c2bAa2a0a.k0a2aAa0b8b0bAa2a0a.l0a2bAa2fAa0a.m0a2aFa0aFa3bFaAa"
      "0a.o0a3c8a3b0b.n0a2a0fAa0a.n0a2d0a2bAa0a.m0a2bAc0a2aAb0a.l0a2bAa2aAa2a0a2bAb0a.k0a1a2bAa2aAa0a2aAa2aAa2a0a.i0a3b2c0d2cAa1a0a.h0a3c0b1a0a.a0c2a3b0a.i0a"
      "3bFa7a0a.b0a7aFa3b0a.h" },
    { 32, 30, -8, 2,
      ".q0a.a0c.z0a1a0a1a3b0a.x0c1a3d0a.v0a1a3d0c.v0a1a0aFa3b0a3a0a.u0c3a0aFa3e0a.s0a8a0a1a3i0a.r0c3j0a.j0a.a0d.b0a1a3c0c3e0a.i0a4a0a4aCc0a.b0d3g0a.jEa4aEa4b"
      "Cc0c1a3d0h.h0a4a0a4a0aFa3c2fAa2aAg0b.g0a.a0cFa3bCa8c2a8a2cAa2aAf0a.k0a4bCa0f8a2bAa2aAb2aAc0a.k0c.f0a2a8a2aAc2a0a2aAa0a.u0a2aAa2aAc0c.v0a2bAa0d.x0eBb0a"
      ".x0aBb0e.x0e2bAa0a.v0a8a2dAa2aAa0a.u0a8a2bAa2aAa2aAa0b.u0a8a2aAa2aAb0a2a0aAa0b.s0a2cAa0b2bAd0b.q0a8a2aAa2a0b8a2bAa2aAa3a1a0a.p0a2cAa0a.a0b2bAa2a3b0a.o"
      "0c2c0a.c0a2b3b1a0a.n0a3e1a0a.b0a7aFa3c0a.n0a7aFa3f0a.a0aFa0a3a1a0a.o0aFa.a1a3d1a0a.b0a.a0b.c" },
    { 32, 31, -8, 0,
      ".s0a.a0c.z0a3a0a1a3b0a.x0c1a3d0a.v0a1a3d0c.v0a1a0aFa3b0a3a0a.u0c3a0aFa3e0a.s0a8a0a3j0a.g0a.a0d.e0c3j0a.f0a4a0aCd0a.d0a1a3c0c3e0a.fEa4aEa4bCc0i3g0a.g0a"
      "4a0b4aFa3c2aAc0a1a3d0a8a2aAc0c.e0a.a0cFa3b2e0eAa2aAg0b.h0a4bCa0f2fAa2aAa2aAa2aAb0a.h0c.e0a2eAa2aAa2a0a2a3bAb0a.p0a2eAa2a0cFa8a3b0a.p0hBa0a.a0b8aFa0a.p"
      "0aBb0bBb0c.c0b.p0a2a0gAa0a.u0a2gAb0a.u0a2cAa2bAa2aAa0a.t0a2cAa2a0a2bAa2aAa0a.s0a2bAa2a0c2bAb0a.s0a2cAa2a1a0a2cAa2a0a.s0a2cAa3a1a0a2aAa2aAa1a0a.s0b3d0a"
      "2bAa2a3a1a0a.r0a3d1a0b2c3b0a.r0aFa3b1a0a.b0a1a3c0a.r0a7aFa0b.b0a3d1a0a.s0b.d0a7a3b1a0a.z.a0aFa0b.z.c0a.f" },
    { 32, 29, 0, 2,
      ".i0c.a0e.a0d.p0b3a1a3a0a3e0a3b1a3a0a.n0a1a3p0a.m0a3a0b3bFc3aFc3b0b1a0a.n0a.b0a3aFa0aFa3aFa0aFa3b0a.a0a.r0a3i0a.u0a1a3h0a.v0a3b0b8a3c0g.p0a3b0c3a0a3a0a"
      "Ac2a3b0a.o0a3a0a3c0a3a0aAb2b0a3c0a.o0a3a0c3a0a2d0a.a0aFa0aFa0a.m0a2a0a3c0a2c0b.c0a.a0a.m0a2bAa0c2c0a.u0a2aAe2c0a.u0a2aAb2aAc2a0b.u0a2aAb2a0dBa0b.t0a2b"
      "Aa0bBb0bAb0a.t0a2aAa0d2aAc0a.t0a8a2b0a2dAc0a.s0c3b0b2cAb0a.r0a2b0a4aCa8a0c2cAa0a.p0a2b0a4aCb3a0a.a0a2cAa3a0a.o0a2b0a4aCb3a0a.b0a2c3a0a.o0a2b0a4aCb0a.c"
      "0a1a3a1a3a0a.n0a3b2b0aEa0a.d0a3c0a.o0a1a3b0a4aCb0a.c0a3a7a3a0a.p0a1aFa3a0aEa0a.e0aFa0a.q0aFa7a0a.a0a.g0a.s0b.t" },
    { 24, 40, 0, -8,
      ".i0aEa0a.t0a4bCa0a.t0aEa0a.t0a4bCa0a.s0a4bCa0a.r0a3c7a0a.r0a3a4b7a.s0a3a4bFa0a.r0b3b0f.a0d.i0a2a7a3a0a3a0b8a3a0b3a1a3a0a.h0a2aAb0aFa0cFa3a0a3d0a.g0a2b"
      "Aa0a3f0a3a0b1a0a.g0a2aAb0a3a0c3c0a.b0a.h0a2bAa0b3c0a3b0a.k0a2aAb0a3f0a.l0a2bAa0a3f0a.l0a2aAb0a3e0a.m0a2bAa0a1a3c1a0a.m0a2cAa8e0a.n0a2aAa2aAf0c.k0a2bAa"
      "2aAc2aAd0a.j0a2cAe2aAa2aAb0a.j0a2aAa2aAc2a0a2aAa2aAa0a.j0h.a0b2bAa0a.i0aBb0bBb0a.a0aFa3c0a.h0a2a0fAa0a.a0b3b0a.h0a2aAa2aAf0bFa3a0a.h0a2aAa2aAb2bAa2aAb"
      "0c.i0a2bAc0a2bAa2aAa0a.k0a2aAa2aAa0a.a0a2bAb0a.j0a2aAa2aAb0a.b0a2bAa0a.j0a2bAb0a.c0a1a3a2a0a.j0a2aAa2aAa0a.c0a3c1a0a.i0a2b3a1a0a.c0a3d0a.i0a1a3c0a.d0a"
      "1a3c0a.h0a3d0a.e0a1a3aFa7a0a.g0a3c1a0a.f0d.g0a7aFa3a1a0a.r0aFa0c.t0a.q" },
    { 24, 40, 0, -8,
      ".j0aEa0a.t0a4bCa0a.t0aEa0a.t0a4bCa0a.s0a4bCa0a.s0b4a7a0a.r0aFa3bFa3a0a.q0a3b4aCa3b0a.o0a3c4b3c0a.n0a3c0b3bAa0a.m0a2bAa0d2aAb0a.l0a2aAb0b8a3a0aAb0a.k0a"
      "8a2aAa0dFa0a2aAa0a.k0a2aAb0a3d0a2bAa0a.j0a2bAa0d3a0a2aAb0a.j0a2aAb0a3c0b2bAa0a.j0a2bAa0a3d0a2aAb0a.j0a2aAa2a0a3d8a2bAa0a.j0a2bAa2a1a3b1a0a2aAb0a.j0a8a"
      "2bAa8a0b8a2aAa2a0a.l0a2aAa2aAa2aAa2cAa0a.l0a8a2aAa2aAa2dAa0a.m0a2bAa2cAa2a0a.n0a8a2bAa2aAa2aAa0a.o0a2aAa2aAd0a.o0i.o0aBb0bBb0b.o0i.n0a8a2bAa2aAa2aAa0a"
      ".n0a2bAa2a0a2aAa2aAa0a.m0a8a2bAa0a2bAb0a.l0a8a2bAa2a.a0a2bAb0a.k0a2bAa2a0a.a0a2aAa2aAa0a.j0a8a2d0a.a0a2bAb0a.j0a2cAa2a0a.a0a8a2bAa0a.j0a8a2aAa2b0a.b0a"
      "2aAa2aAa0a.i0a2d0a.c0a8a2aAb0a.h0a1a3c1a0a.c0a1a3d0a.f0a7b3d0a.c0a3c0a7b0a.e0aFa0a1a3b1a0a.c0a1a3a1a0a1aFa0a.b" },
    { 32, 30, 0, 2,
      ".j0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.x0a1a0a3bFa0a3a0a.v0a3eFa0a3a0c.s0a1a3i0a8a0a.r0a3j0c.r0a3e0c3d0a.b0d.a0a.k0a1a3f0d.b0a4aCc0aCa0a.h0h1a3d0c4a"
      "CdEaCaEa.f0b2dAk3cFa0aCa0aCa0a.e0a8a2dAb2aAa2g4a3bFa0c.a0a.e0a8a2dAa2d8a0f4aCb0a.j0a8a2a0a2e8aAa0a.f0c.l0c2dAa2a0a.x0dAa2aAa0a.x0aBb0e.x0eBb0a.w0a8a2b"
      "0e.w0a8a2dAc0a.v0b8a2bAa2aAc0a.s0b2a0a2a0a2bAa2aAb0a.q0bAa2aAa2aAa2a0b2aAc0a.p0a1a3a2aAa2d0b2bAb0a.p0a3b2d0b.a0a2aAc0a.p0a1a3b2b0a.c0a2bAa0c.p0a3cFa7a"
      "0a.b0a1a3e0a.p0a1a3a0aFa0a.a0a3fFa7a0a.p0b.a0a.b0a1a3d1a.aFa0a.m" },
    { 32, 31, 0, 0,
      ".j0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.x0a1a0a3bFa0a3a0a.v0a3eFa0a3a0c.s0a1a3i0a8a0a.r0a3j0c.r0a3e0c3d0a.b0d.a0a.k0a1a3f0d.b0a4aCc0aCa0a.h0h1a3d0c4a"
      "CdEaCaEa.f0b2dAk3cFa0aCa0aCa0a.e0a8a2dAb2aAa2g4a3bFa0c.a0a.e0a8a2dAa2d8a0f4aCb0a.j0a8a2a0a2e8aAa0b.e0c.l0d2d0c.x0eBb0a.x0bBb0d.x0dAd0a.v0a2bAc2aAc0a.t"
      "0a2cAb0a2bAc0a.s0a2bAb0a.a0a2bAb0a.r0a2bAc0b2bAc0a.p0b2cAb0b1a2d0a.p0a1a3a2bAb2a0b3b1a0b.q0a3b2d0a.a0a3c0a.r0a3b2c0a.b0a1a3b0a.r0a1a3c0a.d0b7a0a.s0a1a"
      "0aFa0a.d0aFa0a.u0aFa7a0a.e0a.w0b.z" },
    { 24, 31, 0, 0,
      ".h0e.d0b.l0a1a3b0a3a0a.c0a3a0a.j0a1a3d0c.b0a3a0a.k0c3e0c3a0a.l0a1a0a3bFa0a3a0c.l0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3j0c.j0a3e0c3d0a.k0a1a3f0e.j0g3c0b3a0a.j"
      "0a8a2bAa2aAa0c3c0a.j0a8a2aAa2aAc0aAa0a3b0a.i0a8a2cAa2aAa2aAc2a8a0a.i0a8b2i0b.j0a8a2d8b0d.l0fBa0a.p0cBb0c.q0eAa0a.q0a8b2bAb0a.q0a8a2aAa2aAb0a.o0a8a0a8a"
      "2aAa2aAb0a.n0b2a0cAc0a.n0a2a0a2a0a2bAb0a.n0a3a0b2bAb0a.p0b1a2aAa2a0a.q0a3b2b0a.r0a1a3c1a0a.r0a3e0a.r0b1aFb0a.u0aFa0a.i" },
    { 24, 27, 0, 0,
      ".f0e.e0c.j0a1a3b0a3a0a.c0a3c0a.h0a1a3d0c.c0a3c0a.h0c3e0a.b0a3c0a.i0a1a0a3bFa0a3a0a.a0a3c0a.h0a3eFa0a3a0b2aAb0a.h0a1a3i0aAc0a.h0a3jAc2a0a.h0a3e0c2aAb2a"
      "Aa0a.j0a1a3eAc2aAa0a.l0eAa2aAa2aAa0a.n0a2bAa2aAa2b0a.o0a2cAa2b0a.o0a8a2e0a.p0a8a2b0d.p0dBb0d.n0aBb0c2bAb0a.m0d2aAa2aAa2aAb0a.l0b8a2eAa2aAa0a.l0a8d0b2b"
      "Ab0a.m0a8a0c2aAa2aAa0a.o0b1a2aAa2aAa0a.p0a3b2bAa0a.q0a1a3c1a0b.q0a3e0a.r0b1aFb0a.t0bFa0a.h" },
    { 24, 31, 0, 0,
      ".g0e.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.b0b.l0a1a0a3bFa0a3a0a.a3b0a.j0a3eFa0a3a0e.i0a1a3i0a8a0b.i0a3j0d.i0a3e0c3d0b.j0a1a3f0e.l0e3c0b3b0a.k0a2aAc2a0aAc3b"
      "0a.k0a2aAa2aAa2aAa2aAc0a.l0a2bAa2aAa2aAa2a0b.l0a8a2b8b2a8a0b.n0a8a2c0d.o0eBb0b.o0bBb0bAb0a.p0c2aAa2aAb0a.o0a8b2dAa0a.p0a8c0a2bAa0a.p0c8a2aAb0a.r0a2aAa"
      "2aAa0a.q0a8a2bAb0a.q0a8a2aAc0a.q0a1a3a2aAb0a.p0a3d8a0a.q0a1a3d1a0a.q0b3e0a.r0b1aFb0a.t0bFa0a.f" },
    { 24, 27, 0, 0,
      ".i0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.p0a1a0a3bFa0a3a0a.n0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3j0c.j0a3e0c3d0a.k0a1a3f0e.k0f3c0bAa0a.k0a8a2bAg0a.l0a8aAa2a"
      "Aa2aAf0a.k0a8a2aAa2aAa2aAa2d0a.k0a8a2a8e0d.m0a8a0aBb0bBa.p0e2aAd0a.m0b8a2dAa2aAb0b.l0b8a2a0a8a2aAa2aAa2aAa0a.l0c8a2d0a2aAa0a.n0a8a2b0b2bAa0a.m0a1a3b1a"
      "2cAa0a.n0a3e0a2a0a3a0a.m0a1a3e0bFa0a.n0a1a3cFa0a.a0a.p0b1a3aFa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".i0d.r0b3d.p0b3f.o0a1a3cFa0a3a0a.n0a1a3b0a3aFa0a3a0a.o0d1a3d.s0a3d.r0a3a0b8a3a.r0f.r0aFa3a0b3a0a.d0b.k0a3dAb0d3a7a0a.j0a7a3b2bAa2aAd0b.k0d2bAa2aAa2aAb"
      "0a.j0a2d0b2cAa2aAa0a.k0a2a8a0f2c0a.l0a2a8b.d0c.l0a2aAc0a.c0c.l0a2aAa2aAb0c2aAb0a.k0a2bAa2aAa2a0a2aAa2aAb0a.k0c8a2a0a2aAa2aAc0a.k0a3b2eAa2aAa0a.l0a3c2c"
      "Aa0a3c0a.k0a3eAa0a3d0a.l0a3cFa0b3aFa3b0a.m0a3bFa0a.a0aFb0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.a0d.o3d0a3d0a.n0a3h0a.l0b1a3e0b3a0a.k0a1a3d0a3c0a.n0f3c0a.p3g0a.p3g0a.j0a.e1a3f0a.i0a3a0a.d0c1a3b0a.j0a3a0k.l0a2aAa2aAa2aAa2aAb8a0a.k0a2eAa2aAa2a"
      "Ab0a.k0a2hAc0a.l0d8a0c2aAb0a.o8a0aBa0bBb0a.m0a2aAa2a0g.l0a2aAa2aAa2aAa2aAa2aAa0a.l0a2bAa2f0a.l0a2d0f.m0a2b0b2a0c.o0a2a0a2c1a3a1a0a.m0a3a0b2a1a3d0a.m0a"
      "3a0b1a3d1a0a.n0bFa3d1a0a.p0aFa0a3a1a0b.r0a.a0b.p" },
    { 24, 27, 0, 0,
      ".k0f.q0a1a3d1a0c.o0c3f0b.n0a1a0a3d0a3b0a.m0a3j0a.l0a3h0a3a0a.k0a1a3h0a3a0a.k0a1a3g0a.a0a.i0b.a0b1a3f0a.j0a3b0a2b0b1a3b0b.k0a3a8a2bAa2b0cAa2a0a.j0a1a2b"
      "Aa2aAg0a.k0a2aAa2aAh0a.j0a3a2bAa2aAf2a0a.k0a7a0bAa2aAc0b8a0a.l0a3a0aBb0aBb0c.l0a8a0hAa0b.k0a8a2bAa2aAa2aAa2aAa2aAa0a.j0a8a2iAb0a.k0b8a2a.d2cAa0a.l0c.e"
      "0a2a0a.l0a8a2b.e2a0aAa0a.j0a1a3a2b.e2a1a3a0a.i0a1a3b1a0a.f3b0a.j0a3c0a.f3a0a.l0a1a0a7a.f0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.f0e.k0a3a0a.d0a1a0a1a3b0a.j0a3a0a.c0c1a3d0a.i0a3a0a.b0a1a3d0c.k0b.a0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.j0c3j0a.j0a1a3c0c3e0a.j0e3g0a.j0a3a"
      "0a1a3d0f.j0a3c0dAd0a.k0a3b2aAa2aAa2aAe0a.j0a3a2cAa2aAa2aAa2aAb0a.k0c2fAa2aAb0a.m0c8b2bAc0a.o0i.p0b3aBa0aBb0a.p0h.o0b2bAc8a0a.n0a2aAa2aAa2aAa2a0a.n0a2a"
      "Aa2aAa2d0a.n0a2bAc0a2a0a.o0a2cAa2b0a2a0a.o0a2aAa2aAa2a0a1a0a.p0a2c1a0a3a0a.p0b1a3b1a0a.p0a1a3e0a.p0a3e0a.p0aFb3a1a0b.q0aFa0c.l" },
    { 24, 28, 8, 0,
      ".d0c.d0a.a0c.k0a3c0a.b0a1a0a1a3b0a.j0a3b0a.b0c1a3d0a.i0a3b0a.a0a1a3d0c.j0a3aAa2a0a1a0aFa3b0a3a0a.l2bAa8a3a0aFa3e0a.j0a3a2aAa2a3i0a.i0a3a2bAa1a3h0a.j0b"
      "2aAa2a0c3e0a.l0a2aAa2aAa3e0a.m0a2dAa2a0c.o0a2bAe0a.p0a2bAa2aAc0a.p0a2bAa2aAb0a.p0a8a2bAa2aAb.q0h.m0e3aBa0aBb0a.l0a2bAa2aAa2a0e.l0a2aAa2aAc2aAc0a.l0a2b"
      "Ac2aAa2aAa2a0a.l0a2cAa2a0a2cAa0a.m0a2aAa2aAa2a0b2a0a.o0a2d1a3a0a.q0a2a1a3c0a.p0a1a3e0a.p0a3e0a.p0aFb3a1a0b.q0aFa0c.l" },
    { 24, 31, 8, 0,
      ".k0a.a0c.r0a1a0a1a3b0a.p0c1a3d0a.n0a1a3d0c.k0b.a0a1a0aFa3b0a3a0a.k0a3b0b3a0aFa3e0a.j0a3b0a3j0a.i0a3b0a3j0a.i0a2aAa0a3b0c3e0a.i0a2bAa0b3g0a.j0a3a2b3c0f"
      ".k0a3a2aAa2a0bAe0a.l0a2bAa2aAa2aAe0a.l0a2bAa2aAa2aAd0a.m0a2fAc0a.p0c8a2aAb0a.o0cBa0e.o0a2a0cBb0b.n0a2aAa2aAa0d.n0a2aAa2aAe0a.n0a2bAc2a0b.n0a2bAa2aAa2a"
      "0a.p0a2cAa2a0a.r0a2aAa2aAa0a.r0a2bAb0a.r0a2c3a0a.r0a8a1a3c0a.p0a1a3e0a.o0aFa3d1a0a.o0aFa0a1a3b0b.q0a.a0c.o" },
    { 24, 37, 8, -7,
      ".z.m0aEa0a.t0a4bCa0a.t0aEa0a.t0a4bCa0a.s0a4bCa0a.r0c4aCa0a.r1a3b0aCa0a.p0c1a3b0b.k0e1a3e0a.k0a8a0a1a3i0a.j0b3c0aFa3c0a3b0a.j0a3dFb3b0a3c0a.j0a1a3f0a3c"
      "0b.k0b3e0a3b0a3a0a.k0a1a0b3d0b3a0a.i0b.b0a3i0a.h0a3b0b.a0d3d0a.i0a3bAb0bAc0d.k0a2bAa2aAa2aAe0a.k0a2aAa2aAa2aAf0a.l0a2eAc2a0a.n0c3a0a2d0a.o0dBb0b.o0a2a"
      "Aa0e.o0a2aAa2aAa2aAa2a.p0a2bAc2a0a.o0a2bAb2b0a.p0a2aAa2a0c.q0a2bAa2aAa0a.r0a2bAa2b0a.r0a2bAa2a1a0a.r0a2a1a3c0a.p0a1a3e0a.p0a3d1a0a.p0aFa1a3a1a0b.p0aFa"
      "0d.o" },
    { 24, 37, 0, -7,
      ".z.z.b0aEa0a.t0a4bCa0a.t0aEa0a.t0a4bCa0a.s0a4bCa0a.d0a.n0a4bCa0e3a.m0a4bCa3aFa0a1a3c.m0a4b3bCa0a3c0a.n0a4a3bCa3e.o0a3b0a3aFa0a3aFa0a.n0a2aAa0a3aFb3b0a"
      ".n0a2bAa0a3e0a.m0a2aAb0a3d0a8a.m0a2bAa0a3a0a3b0b.b0a.k0aAa2a0a1a3a0c.b0a3a0a.j0a2aAa0a2cAa.c0aFa0a.j0a2aAa2aAc0a.c0a3a0a.j0a2bAa2aAc.d0a.k0a8a2bAc2a.q"
      "0a2aAa2aAb0a.q0a8a2a0cBa.r0aBb0d.q0d2aAb0a.p0a8a2bAa2aAb0a.p0a8a2dAa0a.q0b8a2aAa2aAa0a.r0a2bAb0a.r0a2cAa0a.r0a2bAa2a0a.q0b8a2b0a.q0a1a3b1a2a0a.q0a3d8a"
      "0a.r0a3d1a0a.r0a1a3b7aFa0a.r0dFa0a.d" },
    { 24, 32, 0, 3,
      ".e0b.a0d.a0c.k0b1a3a0a1a3c0a1a3b.c0a.f0a1a3l.b0a3a0a.e0a3a0a3a1a3h0a.b0aFa0a.f0a.a0a3bFb3aFb3a0a.c0a3a0a.h0a1a3a0aFa3a0aFa3a0a.d0a.i0a1a3g0a.n0a1a3h0a"
      ".m0a1a3a0a3c0b3a0a.n0a1a3a0a3b0b3a0a.n0b1a3a0a3c0b.n0a2cAa0cAa2a.m0a2bAa2bAe.m0a2aAa2bAa2aAd.m0a2c0a2aAb2a0c.l0a2aAa2a0a2b0cBa0b.k0a2bAa0cBb0bAa0b.j0a"
      "2aAb0a.a0c2aAc0a.j0a2bAa0a.b0a2aAa2aAc0a.i0a2cAa0a.b0a2aAa2aAb0a.j0a2aAb0a.c0a2aAa2b0a.j0a2a3b0a.b0a2aAa2b0a.l3c0a.a0a1a2bAa2a0a.k0a3a4b3a0a3cAa2a0a.l"
      "0a3a4bCa0a1a3d1a0a.l0a4bCa0b1a3e0a.k0a4bCa0a.a0b3d0a.k0a4bCa0a.c0a1a3aFa0a.l0aEa0a.e0bFa0a.k0a4bCa0a.f0a.m0aEa0a.z.k" },
    { 24, 30, 8, 4,
      ".d0a.e0e.l0a3a0a.c0a1a3d0c.a0c.e0a3b0a.c0b1a3b0a3b0a3c0a.d0a3b0a.e0a3i0a.e0a3a0a.b8a0b3a0a1a3e0a3a0a.e0a2aAa0c1a3i0b.g0a2aAa0c3i0a.h0a2bAa0a1a0a3g0a.j"
      "0a2bAa0a3h0a.k0aAa2aAa0a3f0a.l0a2aAa2aAa2a1a3c0a.n0a2aAd2b7a0a.n0a2bAf0a.n0a2aAa2aAb8a2aAa0a.m0aBa0bAb8b2aAa0a.k0bAa0bBb0a8b2aAa0a.j0aAa2aAb0e2b0a.j0a"
      "2bAa2aAa2c0b2aAa0a.j0a2aAa2c0c.a0a2b0a.k0a2aAa2a0c.a0a8a0c.k0a2cAa2a0a.a0a3c0a.l0a2cAa1a0b3aCa3a0a.m0a2a3d0a3a4a3a0a.l0a1a3d0a4aCb0a.l0a1a3d1a0a4aCb0a"
      ".l0a3d0c4aCb0a.k0aFb3a1a0a.c0aEa0a.l0aFa0c.c0a4aCb0a.l0a.g0aEa0a.z.g" },
    { 32, 29, -8, 1,
      ".z.a3a0a.w0a.f3b0a.u0a1a.f0b.u0a1a0a.f0a.v0a3a0a.f3a0a.s8a0a3c.f3b0a.q0c3c.f3b0a.h0a.a0e.b0a1a3c0a.f3b0a.g0a4a0aCe0a.b0d3a.f3a0a.hEa4aEa4aCe0c1a3c0a3a"
      "Ac0c.h0a4a0a4cFa3bAb2aAa2a0c2aAa2aAd0a.h0a.a0c8a3c2e0c2cAa2aAb0a.l0aFa3aCa2a0e.b0a2cAa2aAa0a.m0a4b0a.h0b2bAb0a.n0b.j0bAa2aAb0a.x0aBa0f.w0eBb0b.v0a2aAa"
      "2aAa0e.v0a2bAa2d0a.v0a2bAa2c0b.w0a2aAa2aAa2a0a.y0a2bAa2a0b.z0a2bAa2aAa0a.y0b2bAa2a1a0a.z0a2a3d0a.y0a1a3c1a0a.x0a1a3d0a.x0aFa3c1a0a.y0aFa0d.d" },
    { 32, 31, 0, 0,
      ".h0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.x0a1a0a3bFa0a3a0a.v0a3eFa0a3a0c.s0a1a3i0a8a0a.r0a3j0c.r0a3e0c3d0a.d0d.a0a.i0a1a3f0d.d0a4aCb0aCa0b.h0f1a3d0e4a"
      "CcEaCaEa0a.g0a2bAm3cFa0bCa0b.g0a2aAc2aAa2aAa2g3bFa0c.a0a.g0a2bAb8a2d0f4aCb0a.l0a8a2d8b0b.f0c.m0b2cAa2a0a.x0a3a0e.y0dBb0a.y0a8a0f.x0a8a2bAa2aAa0a.y0a8a"
      "2bAa2aAa0a.y0a2a0a2aAb0a.y0b2cAa0a.x0a2bAa2aAb0a.w0a1aAb2aAa2a0a.w0a3c1a2b0a.x0a1a3d0a.z0a3d1a0a.z0a1a3c0a.z.b0a1a3aFa0a.z.b0bFa0a.s" },
    { 24, 32, 0, 0,
      ".g0c.a0e.a0d.h0b3a1a3a0a1a3d0a3b1a3a0a.f0a1a3p0a.e0a3a0b3k0b1a0a.e0b.b0a3j0a.a0a.j0a3i0a.m0a1a3h0a.n0a3h0a.n0a3h0a.n0a1a3f0a.p0a1a3e0a.p0h.p0a2aAa2aAc"
      "2a0a.n0a2aAa2aAe0a.n0a2bAg0a.m0a8a2bAc8aAb0a.m0a2bAd8a2aAb0a.l0h2bAa0a.l0bBb0bBb8a2b0a.l0i2aAa0a.l0a2bAa2aAc0a3b0a.l0a2aAa2aAb2aAa0c.m0a2bAb2aAa2aAa0a"
      ".n0a2aAb2e0a.n0a2d0a2bAa0a.n0a2bAb0a2c0a.o0a2bAb1a3b0a.o0a2d3b1a0a.o0a1a3c0a.q0a3f0a.p0a3e1a0a.p0a3a1a.l" },
    { 24, 32, 0, 0,
      ".k0e.a0c.k0d1a3d0a1a3b0a.h0b3b1a3k0a.f0a1a3l0b1a0a.f0a3a0b3j0a.a0a.g0b.b0a3i0a.m0a3i0a.m0a3i0a.n0a3h0a.n0a1a3g0a.o0a1a3e0a.p0h.o0a8a2aAa2aAa2aAa0a.o0a"
      "2cAa2aAa2b0a.m0a8a2dAa2c0a.m0a2b8a2cAa2a8a0a.l0a8a2b0a2e0b.l0a8a2b0g.m0a8a2a8a0aBc0aBa0b.l0a2b0hAa0a.k0a3b0a8a2cAa2aAa2a0a.l0c2cAa2aAa2a3a0a.m0a8a2dAb"
      "2a0a.n0a8a2eAa2a0a.n0a8a2b0a2aAa2b0a.n0a8a2b0a2bAa2a0a.n0a3c8a2c0a.o0a3b1a8a2c0a.r0a1a3b1a0a.r0a3d1a0a.p0a1a3e0a.q0d3b0a.e" },
    { 24, 32, 0, 0,
      ".h0b.a0e.n0b1b0a1a3a1a3b0d.i0a1c3a1a3f1a3b0a.h0a1a0b1a3a1a3i0a.h0a.b0a1a3g0b1a0a.k0a3i0b.l0a1a3a1a3f0a.m0a3a1a3g0a.m0a1a3a1a3e0a.o0a1a3a1a3d0a.o0a1d3a"
      "1a0a.q0g.p0a8a2e8a0a.n0a8a2a8a2e0a.n0a2a8a2a8a2e0a.m0a8a2a8a2c8a2b0a.m0b8a2a8a2b0a8a2aAa0a.m0g2a8a2a0a.m0aBa0bBb0a8a2aAa0a.m0f2a0a2a3a0a.l0a8b2e0a3b0a"
      ".l0a8a2f0c.m0a8b2d0a2a0a.n0a8a2d0a2a0b.n0a8b2b0a2a0a2a0a.n0a8a2c0b2a0b.o0a2d1b3a0a.o0a8a2c1a3a1a0a.o0a1a3b1a0a.q0a1a3d0a.q0a3a1a3c1a0a.p0a1a3a0d.h" },
    { 24, 32, 0, 0,
      ".k0e.a0c.k0d1a3a1a3a1a0a1a3b0a.h0b8a1c3e1a3d0a.f0a8a1b8a1a3a1a3f0b1a0a.f0a1a0b1a3a1a3g0a.a0a.h0a.b0a1a3a1a3e1a0a.m0a8a1a3g0a.m0a1a3a1a3e1a0a.n0a1a3a1a"
      "3c1a3a0a.n0a8a1a3a1a3a1a3a1a0a.o0a8a1c3a1a0a.p0h.o0a8a2a8a2a8a2a8a0a.o0a2a8a2a8a2a8c0a.m0a2a8a2a8a2a8a2a8b0a.m0a8a2a8a2a8a2a8c0a.l0a8a2a8a0a8a2a8c0b.l"
      "0a2a8a2a0g.m0a8a2a8a0a3a0b3aBa0b.l0a2a1a0h1a0a.k0a1a3a0b2a0a2a0a2a0a3a0a.l0c8a0a2a0a2a0a2a0a.n0a8a0a2a0a2a0a2b0a.n0f2c0a.n0a8a0a2a0a2a0a2b0a.n0f2c0a.n"
      "0a1a0a1a8a2c0a.o0a3a1a3a8a2b0b.r0b1a0a1a0a.r0a1a0a1a3a1a0a.p0a1a3a1a3a1a3a0a.q0d1b0a.e" },
    { 24, 32, 0, 0,
      ".h0b.a0f.m0c1a0a1a8a1a8a1a0d.i0b1b8a1a8a1a8a1a3a1a8a1a8a0a.h0a1a0b1a8a1a8a1a3a1a3a1a3a1a3a0a.h0a.b0a8b1a3a1a3a1a8a0b1a0a.k0a8a1a8a1a3a8a3a1a8a0b.l0b8a"
      "1a3a8a3a8b0b.m0a8a1a8a1a3a1a3a1a8a0a.n0a8a1a8a1a3a1a8a0a.o0a1a8a1a8a1a8a1a0a.o0a8a0a1b8a0b.p0h.p0b8f0a.n0b8a0a8e0a.n0a8a0a8a0a8e0a.m0b8a0a8a0a8d0a.m0c"
      "8a0a8b0a8c0a.m0g8b2a0a.m0a1b0a1b0a8a2a8a0a.m0h8a1a0a.l0b8a0a8a0d1a8a0a.l0a8a0i.m0b8a0a8a0e.n0c8a0f.n0b8a0a8a0a8a0c.n0a8a0h.o0a8a0a8b0d.o0b8a0a8a0d.o0c"
      "1a0b.q0c1a0a1a0a.q0b1a0a8a0a8a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFa3a0a.m8a3b0a.j0c3b0a.jFa3a0d.j8a3b0a3b0c.a0a.e0a3b0b3c0b3a0a.d0a3a2a0aFa3e0a3a.d0a2aAa0a3a0a3d0b.d0aAa2a0b1a3b0a3a0a.e0a2aAa0b3b0b3a0a.e0aAa2a"
      "0a3a0c3a0b.e0a2aAa0a3e0a.f0a2b0a1a3c0a.g0a2aAa2a0d.i0a2aAa2aAa2b0a.h0a2bAa2aAb0a.h0a2cAc0a.h0cAa2aAb0a.h0h.i0bBa0aBb0a.i0a2a0f.h0a2cAc0a.h0a2bAb2aAa0a"
      ".h0a2cAa0a2a0b.g0a2bAa2a0aAa1a3a0a.f0a2cAa0a2a3b0a.f0a2bAa2a0a2a3b0a.g0a2bAa2a0a3a0a.h0a2dAa0a.j0a2d0a.k0a2a3b0b.j0a1a3b1a0a.j1a3c0a.j0a3c0a.j0a7a1a3a"
      "0a.j0aFa0c.e" },
    { 16, 37, 0, 0,
      ".l0d.k0a3bFa0a.k0a3aFa0a.j0d8a.i0b3a0a3b0a.d0e3b0a3bFa0a.c0a3a0b3c0b3a0b.c0a3a0a3eFa0a2a0a.d0c3a1a3b0a3aAa2a0a.f0a3a0a3c0b2b0a.e0a1a0b1a3a0b2b0a.e0b3a"
      "0c3a0a2b0a.f0a1a3c0a2c0a.g0a1a3b0a2c0a.h0d2b8a0a.h0a8b2d0a.h0a8a2a8a2c0a.h0a8b2d0a.h0c8a2c0a.h0a3aBa0d.i0d3b0b.h0a2b0e.f0c2e0b.e0a8b0a2f0a.d0a1a8a2a8a"
      "0a2bAa2b0a.c0a1a3a2a8a2a0a2aAa2aAa2a0a.c0a3c2a0b2bAa2a0a.d0a3c0c2aAa2b0a.d0a1a3a0a.a0a2cAa0a.f0aFa0a.a0a2bAa2a0a.g0a.a0a1a2aAa2a0a.i0a1a3b2aAa0a.i0a1a"
      "3c2a0a.j0a3c1a0a.k0a1a3aFb0a.k0cFa0a.n0a.f" },
    { 24, 18, 0, 0,
      ".a0e.c0b.m0aFa3d0c1a3a0a.l0a3d0a3a1a0c1a0b.k0bFa0c3g0a.l0bFa3a0a3a0aFa3d0a.l0a8a3dFa3d0a.m0a3b8a3d0a3a0b.l0a3b0a1a3d0aAa3a0a.k0a2aAb0a1a3b0a2b3a0a.l0a"
      "2b0e2a1a3a0a.l0a2aAa2aAc0aAa0f.i0a2bAa2aAa0bAa0b1a3b1a0a.i0a2b0c2aAc3d0a.j0c2bAa2aAb1a3c0a.k0a2dAa2c1a3b0a.l0a2f0cFa0a.m0a2c0b.c0a.o0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0a2aAg1a3b0a.j0d2bAa2aAa2a3c1a0a.h0b1a3b0b2aAa2a1a3d0a.g0a1a3f0d1a3c0a.h0a1a0a1a3d0a2a0dFa0a.h0b3g0b.c0a.h0a2a0aFa3f0aAa0a.j0a2a0a1a3b0aFa0a3b0a"
      "Aa0b.h0a3a0a1a3f0a3a0a2b1a0a.g0aFa3a8a0a3d0c2aAa2aAa3a0a.g0d1a3a0b8bAa2bAa2a3a0a.j0d2b8a2e3a0a.k7a3c2bAa0a2a1a3b0a.k0bFa3b2a0a.a0a3c0a.m0d.c0aFa0a.g" },
    { 24, 21, 0, 3,
      ".k0d.a0b.p0a1a3c0a3b0a.p0b1a3e0b.p0aFa3f0a.n0bFa3b0aFa3c0a.j0d1a3bFa0aFa3a1a3b0a.g0bAb0a1a3g0b3a0a.f0a2aAa2aAa0b3f0a.b0a.f0a2e0a8a0a3c0c.h0a3a2c0hAb0a"
      ".h0a3bFa0c3a0a2cAa2aAb0a.g0aFa3a0a.a0b2a0b2cAa2aAa0a.h0b.c0a2b3a0a2a0a2aAb0a.m0a2c0c2bAa0a.n0c.b0a2aAb0a.s0a2bAa0a.s0b2b0a.s0a3a0c.r0aFa3c0a.s0a3aFa3a"
      "0a.t0c.d" },
    { 16, 27, 0, 5,
      ".b0b.a0e.a0b.d0a3a1a0a3e0a1a3a0b.a0a3m1a0b1a0a3aFa0aFa3aFa0aFa3a0b3a0a.a0b3aFa0aFa3aFa0aFa3a0a.a0a.c0a3i0a.e0a3h1a0a.e0b3b0b8a3b0a.f0b3b0c3b0a.g0a3a0a"
      "3c0a3a0a.f0c3a0c3a0a.f0a2bAa0eAa0b.c0a2bAa2aAc2aAd0a.b0a2aAa2aAa0aAa2aAa2aAa2aAb0a.a0a2b8a0a2dAa0aAa2aAa0a.a0a2c0dAa2a0bAc0a.a0a7a3bFaBa0d.a0aAb0a.a0a"
      "3aFa3a0a2a0aBb0bFa3b0a.b0cAa2a0a2b0a.a0a3b0a.b0a2cAa2d0a.a0a7a0a.b0a2bAb0a2c0a.b0a.c0a2aAa2aAa0d.g0a2bAb0a.j0a3d0a.i0a3aFb3a1a0a.i0a3aFa3a1a0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0e2aAa2aAa2aAa3c0a.h0a1a3a0a1a3a0a2cAa3cFa0a.f0b3g0d7a0c.f0a1a3f0c.c0a.h0a3c1a3d0b.n0d3aFa0a3c0a.n0a1a3bFa3e0a.m0a1a3f0a8a0a.n0a1a3d1a0c.o0dFa0a"
      "7a0a.m0a.a0a8a2c3c.m0a1a0b8a2d3a0a.l0a1a3b0a7a2a0b8a0a.m0a1a3a2b0a2a8b0b.n0a1a3a2a0a2c8a0a.p0b2d0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a1a3b2a0d.o0e2cAa0a.m0b1a3b0b2cAa0a.k0a1a3f0e.j0a3e0a3a0a2c0a.j0a1a3f0a2b0aAa2a0a.i0a3fFa0a2a0b3b0a.h0b3b0aFa0a3c0c3b0a.g0a1a0a1a0a1a3f0aFa0a7a"
      "0a.f0a1a3a0d1a3c0a8a0c.a0a.f0a3b0a2a8b0b3b0b.k0a3b0a2a8a2a0e.l0a1a3b8a2a0a2b3b0a.m0a1aFa0a2b0a7a0b.oFa0d.a0a.j" },
    { 24, 21, 0, 3,
      ".f0b.a0d.p0a3b0a3d0a.m0b1a3e0b.m0a3fFa0b.m0a1a3bFa0a3bFa0a.m0a1a3cFa0aFa3c0d.i0a1a0b1a3g0a2aAa0b.h0a.b0a3f0bAa2aAb0a.k0b1a3b0a8a0a2cAa2a0a.i0a2b0h2bAa"
      "3a0a.g0a2aAa2aAa2c0aBa0cFa3b0a.g0aAa2aAa2c0b2a0b.a0a3aFa0a.g0a2aAb0a2a0a3a2b0a.c0b.h0a2bAa0c2c0a.m0a2aAb0a.b0c.n0a2bAa0a.s0a2b0b.t0b3a0a.s0a3cFa0a.r0a"
      "3aFa3a0a.t0c.q" },
    { 16, 27, 0, 5,
      ".c0b.a0e.a0b.c0b3a1a0a3e0a1a3a0a.a0a1a3m0b3a0b3aFa0aFa3aFa0aFa3a0a1a0a.a0a.a0a3aFa0aFa3aFa0aFa3a0b.d0a3i0a.e0a1a3h0a.f0a3b0b8a3b0b.f0a3b0c3b0b.f0a3a0a"
      "3c0a3a0a.h0a3a0c3a0c.e0b2a0eAc0a.c0a2aAa2aAa2aAc2aAc0a.a0a2aAa2aAa2aAa2aAa0aAa2aAb0a.a0a2c0aAa2d0a8a2aAa0bAa2aAa0b2b0d2aAb0b2b0a.a0dBaFa3b7a0a.a0a3bFa"
      "0bBb0a2a0a3aFa3a0a.a0a3b0a.a0a2b0a2b0c.b0a7a0a.a0a2fAb0a.c0a.b0a2c0a2aAa2aAa0a.g0d2bAb0a.j0a2aAc0a.j0a3d0a.j0a1a3aFb3a0a.j0a1a3aFa3a0a.k0d.b" },
    { 24, 29, 0, 3,
      ".i0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.p0a1a0a3bFa0a3a0a.a0b.k0a3eFa0a3a0b7a0a.j0a1a3i1a3a0b.i0a3i1a0bFa0a.i0a3e0cAa3a0d.j0a1a3eAd0b.k0a2bAa2aAa2bAa"
      "0b7a0a.k0a2aAa2a8a2b0b.a0a7a0a.k0a2c8b0b.b0a7a0a.k0a2dAb0a.b0a7a0a.k0a2bAa0d.b0a7a0a.k0eBb0b.a0a7a0a.l0aBb0cAb0b7a0a.l0d2cAb0a7a0a.m0a2b0a2aAc0a7a0a.n"
      "0c2bAb0a7a0a.p0a2aAa2aAa0a7a0a.p0a2bAb0a7a0a.p0a1a3bAa0a7a0a.p0a3eFa7a0a.p0a1a3b1a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".z.g0d.s0a1a3c0c.o0a1a3a0a3e0a.n0a3a0a1a0a3bFa0a3a0a.a0b.k0a3eFa0a3a0b7a0a.j0a1a3i1a3a0b.i0a3i1a0bFa0a.i0a3e0cAa3a0d.j0a1a3bAg0b.k0a2a0b2aAa2aAa2a0b7a"
      "0a.k0a2aAa2aAa2aAa0b.a0a7a0a.l0a2aAa2b0b.b0a7a0a.l0a2d0e7a0a.l0a2b0bBaAc0a7a0a.m0e2aAa2aAa0b.m0bBb0a2bAb0b.n0c2a0a2bAa0b.n0a2b0a2bAb7a0a.o0c2aAb0a7a0a"
      ".p0a1a3bAa0a7a0a.p0a3eFa7a0a.p0a1a3b1a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".j0a.a0c.r0a3a0a1a3b0a.p0c3e0a.n0a1a3d0c.k0b.a0a1a0aFa3b0a3a0a.l0a7a0b3a0aFa3e0a.j0b3a1a3j0a.i0aFa0b1a3i0a.i0d3a2a0c3e0a.j0b2cAa3f0a.k0a7a0b2cAe0a.k0a"
      "7a0a.a0b2bAb2aAa0a.k0a7a0a.b0b2aAa2aAb0a.k0a7a0a.b0a2cAa2aAa0a.k0a7a0a.b0d2aAb0a.k0a7a0a.a0bBb0e.k0a7a0b2b0cBb0a.l0a7a0a2cAb0d.l0a7a0a2bAb0a2aAa0a.m0a"
      "7a0a2aAa2aAa0c.n0a7a0a2bAb0a.p0a7a0a2aAa2aAa0a.p0a7a0a2a3b1a0a.o0a7aFa3e0a.o0aFa0a1a3b1a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".z.i0d.q0c1a3c0a.o0a1a3d0a3b0a.j0b.a0a1a0aFa3b0a3a0a3a0a.j0a7a0b3a0aFa3e0a.j0b3a1a3j0a.i0aFa0b1a3i0a.i0d3a2a0c3e0a.j0b2bAa2aAb1a3c0a.k0a7a0b2aAa2aAb0b"
      "Aa0a.k0a7a0a.a0b2bAa2aAb0a.k0a7a0a.b0b2bAb0a.l0a7a0e2aAa2aAa0a.l0a7a0a2cBa0bAb0a.l0b2aAa2aAa0e.m0b2bAa2a0aBb0b.m0b2aAa2a0a2a0c.n0a7a2bAb0aAb0a.n0a7a0a"
      "2bAa0c.o0a7a0a2a3b1a0a.o0a7aFa3e0a.o0aFa0a1a3b1a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".n0e.r0a1a3b0a3a0a.o0b1a3d0a.o0a1a3c0c.p0aFa3b0a3c0a.l0dFa3g0a.j0b1a3j0a.b0a.g0b3k0a.a0aFa0a.f0a1a3c0b3f0c3b.g0d3g0aAc3b.h0a1a3c0eAb2a0a3b.a0gAk2a0a.a"
      "0cFa3b1aAc2aAa2aAa2aAe8a0a.e0a3c2gAf0a.f0aFa3a0e8a2aAa2aAd0b.g0b.e0a2bAa2aAa0c.o0gBa0a.o0aBb0aBb0b.p0fAa0a.o0a2aAa2aAa2aAa2a0a.n0a2aAa2aAc2aAb0a.l0a2a"
      "Aa2aAa2aAa2a0bAa0a.l0a2bAc2a0a2bAa0a.k0a2bAa2aAa2a0a2bAa2a0b.j0a2aAa2aAa2a0c2b0aAb0b.g0a2cAa2a0a.d0b2bAa1a0a.e0b2e0a.c0b1a3e0a.c0a3a1a8a2c1a0a.b0a7aFa"
      "3e1a0a.b0a7a3g0a.b0aFa0a3c1a0b.c0aFa0a3e1a0a.m" },
    { 24, 30, 0, 2,
      ".g0e.r0a1a0a1a3b0a.p0c1a3d0a.n0a1a3d0c.n0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.j0c3j0a.j0a1a3c0c3e0a.k0d3g0a.l0a1a3d0f.m0f2aAa2aAb0a.p0a2cAc0a.q0a"
      "2aAa2aAa0aAa0a.l0e2bAb0aAa0a.k0aFa3b2aAa2aAa2a0a2a0b.l0a3c2b0dBa0a.l0aFa0eBb0d.l0a.c0d2aAb0a.o0a2bAa2aAd0a.m0a2bAa2aAa2aAa0aAa0a.m0a2aAa2aAa2aAa2a0aAa"
      "0a.l0a2cAa2a0cAa2aAa0a.k0a2bAa2b0b2bAa0aAa0a.j0a2aAa2b0a.a0a2dAb0a.h0a2cAa2a0a.c0a3d1a0a.f0b2e0a.b0b1a3e0a.d0a3a1a8a2c1a0a.a0a7aFa3e1a0a.c0a7a3g0a.a0a"
      ".a0a3c1a0b.d0aFa0a3e1a0a.m" },
    { 32, 28, -8, 4,
      ".l0f.y0a1a3a0a1a3b0a.x0a3a0a3e0a.v0a1a3d0c.v0aFa3a0aFa3a0a3a0a.u0cFa3a0aFa3d0a.s0b8a0a3i0a.r0a1a0b3i0a.s0a1a3c0b3e0a.t0d3f0a.o0g1a3d0h.k0a3bAd2aAa0c2b"
      "Aa2aAe0a.i0a3c2lAa2aAa2aAa2aAa0a.h0aFa3a8a7a0g8a2d0c2aAc0a.h0d.g0b2f0a2aAb0a.u0a8a2e0a2aAa0a.v0b8a2b0a3bAa0a.v0a2cAa0a7a3b0a.u0a2bAd0bFa0a.t0a2bAa2aAa"
      "2bAa0b.t0a2bAa2aAa2aAa0aAa0aAa0b.r0a2cAa2a0b2dAa2a0b.p0a2bAa2aAa0b2cAa2aAa3a1a0a.o0a2cAa2a0a.a0d1a3c0a.o0a2e0a.c0a1a3d0a.m0c1a3b1a0a.c0aFa7a3c0a.m0a7b"
      "3f0a.b0aFa3b1a0a.n0aFa0a3e1a0a.m" },
    { 24, 30, 0, 2,
      ".f0c.a0b.q0a1a3b0a1a3a0a.o0a1a3d0a3a0b.o0c3b0a3c0a.o0a1a0a3bFa0a3aFa0a.n0a1a3cFa0a3aFa0b.h0b.b0a1a3h0a8a0a.f0a3aFa0a.a0a1a3h0b3a.f0a3b0a.a0a1a3d0b3d0a"
      ".f0a3bFa0a.a0a1a3e0d.g0a2a0i3e0a.g0a2bAa2aAe2dAb2a0e.c0a2bAa2aAa2aAa2aAk3a0a.c0b2eAa2aAe2aAa2aAa2a3b0a.d0c2cAe8a0e3b0a.g0a2cAc2a0a.e0aFa0a.h0a2d0c.f0a"
      ".i0fBb.p0aBa0aBb0c.p0eAa2aAa0a.n0a8a2eAc0a.m0a8a2dAa2aAc0a.l0a8a2b0a2bAa2aAb0a.i0e8a2b0a2dAb0a.g0a1a3a8c2b0a.a0a2bAa2aAa0b.f0a3c2c0a.c0a2bAb2a0a.f0a1a"
      "3c1a0a.d0a2aAa2aAb0a.g0a3c7a3a0a.b0a1a3e1a0a.g0a1a3aFa1a0a.b0a3gFa0a.n0a1a3d1a3aFa0a.a" },
    { 24, 30, 0, 2,
      ".k0c.a0a.r0a1a3b0a3a0a.p0a1a3d0c.p0c3e0a.p0a1a0a3bFa0a3a0a.n0a3eFa0a3a0c.k0a1a3i0a8a0a.j0a3c0c3d0c.j0a3b0a3cFa0a3d0a.k0b2a3bFa3b0d.k0b2aAb3a0a3e0a.k0a"
      "2aAb0h.k0a2cAa0a2aAa0a.o0a2bAb0aAb0b.n0a2aAa2aAa0aAa0a3b0a.m0bAb0aAb0a3b0a.n0a3a0fFa0a.n0dBb0c.o0a2a0f.o0a2cAa2aAb0a.n0a2b0a2bAa2aAb0a.m0a2b0a2eAb0a.k"
      "0a2cAa0a2cAa2aAa0a.h0d2bAa2aAa0a2cAb0a.g0a1a3a2cAa2aAa0a.a0a2aAa2aAa0a.g0a3b2d0b.b0a2bAc0a.f0a1a3c1a0a.d0a2cAb0a.g0a3c7a3a0a.b0a1a3d1a3a0a.g0a1a3a7a3a"
      "0a.b0a3fFb0a.n0a1a3d1a3aFa0a.b" },
    { 32, 27, 0, 5,
      ".m0a.a0c.z0a1a0a1a3b0a.z0a1a3d0b.y0c3d0a.w0a1a3a1a0a3bFa0a.v0a1a3fFa0d.s0a1a3j0b.r0a1a3j0b.r0a1a3e0b3d0a.o0e1a3f0d.n0bAa2aAa2dAg0c.l0a2aAa2b8a2aAa2aAc"
      "2aAa2aAa2aAc0f.f0a2c8a2aAa2aAc2gAa2aAb3cFa.g0d2bAa2aAa2b0f2d3c0a.j0c2aAa2b8a0a.e0e3aFa0a.j0bBa0e.k0b.j0fBb0a.w0a2a0a2b0e.u0a2b0a8a2dAb0a.q0c8a2aAa2a0b"
      "2bAa2aAb0a.n0b8c2aAa2aAb0a2cAc0a.m0a1a3a8a2bAa0aAb0a.a0a2cAb0a.m0a3b2d.a0b.b0a2bAb0a.n0a1a3c1a0a.d0b2aAa2aAa0a.o0a3c7a3a0a.b0a1a3d1a3a0a.o0a1a3a7a3a0a"
      ".b0a3fFb0a.v0a1a3d1a3aFa0a.j" },
    { 24, 32, 0, 0,
      ".m0a.a0c.r0a3a0a1a3b0a.p0c1a3d0c.l0a1a3d0d3b0a.j0a1a0aFa3b0a3a0a.a0a3b0a.j0a3a0aFa3e0a.a3a2a0a.h8a0a3j0a2aAa0a.g0c3j0a2aAa0a.g0a1a3c0c3e0aAa0a.i0d3g0a"
      "2aAa0a.j1a3d8b2b8a2aAa0a.m0c2aAa2aAb0b.n0a2b8a2aAc0a.n0a2b8a0a8a2aAa0a.n0b2a0b2aAa2aAa0a.m0a3c2bAa2aAb0a.l0aFa3c2aAa2aAa0b.n0bFa0bBa0bBa0a.n0a2c0eAa0a"
      ".l0a2cAa2cAa2aAb0a.k0a2bAa2aAa0a2bAc0a.k0a2cAa0b2cAc0a.j0a2bAb0a.a0a2aAa2aAb0a.j0a2cAa0a.a0a2bAc0b.j0a2aAa2aAa0a.a0a2bAc1a0a.i0a2bAa3a1a0a.a0a2bAb3a1a"
      "0a.i0a3d0a.a0a2cAa3b0a.h0a3d1a0a.b0b1a3c0a.h0aFa3b1a0a.c0a3d1a0a.h0a7aFa0b.d0a7a3b1a0a.j0b.g0aFa0b.u0a.e" },
    { 24, 31, 0, 1,
      ".j0a.a0c.r0a3a0a1a3b0a.p0c1a3d0a.n0a1a3d0c.n0a1a0aFa3b0a3a0a.m0c3a0aFa3e0a.k0a8a0a3j0a.j0c3j0a.j0a1a3c0c3e0a.k0d3g0b.k0a1a3d0a8a2aAa8a2aAa0c.f0bAa0d2e"
      "Af0b.c0a2a8a2d0a8a2cAh3a0a.a0a3c0e8a2bAa2aAa2a0cAa3c0b3b0a.e0a8a2bAa2a0c.a0a3bFa0b7a0a.f0fBb0a.a0aFa0b.b0b.f0aBa0aBb0d.b0a.l0f2b0a.o0a2dAa2aAb0a.m0a2f"
      "Aa2aAb0a.l0a2bAa2a8a2bAc0a.k0a2bAa2aAa0a8a2bAa2aAa0c.h0a2cAa0a.a0a2aAa2aAa2aAa2a1a0a.g0a2bAb0a.b0a2f3a0a.g0a2aAa2aAa0a.c0b2c3b0a.h0a2aAa2a1a0a.d0a3a1a"
      "3b0a.h0a2b3b0a.d0a3d0a.h0a3d0a.d0a3a7b1a.i0a3c1a0a.e0a7a0a.j0aFa3a1a0a.g0a.k0a7aFa0a.l" },
    { 24, 32, 0, 0,
      ".f0c.a0a.r0a1a3b0a3a0a.l0c.a0a1a3d0c.k3c0a.a0c3e0a.j3d0a.a0a1a0a3bFa0a3a0a.i3aFa0a7a0b3eFa0a3a0c.g0e1a3i0a8a0a.f2aAb0b3j0g.b0a2aAa0b3e0c3d0aAb3b0a.a0a"
      "2aAb0b1a3f0d2aAa2a3c0a.a0a2aAb2a0e1a3d0dFa8aFa0a.a0a2bAf2a0e.d0c.c0a2bAa2aAa2aAe2a0a.k0b2cAa2aAd2a0a.m0b2bAc0d.o0fBb0a.o0aBa0aBb0d.o0fAc0a.m0a2eAe0a.l"
      "0a2bAa2aAb2aAc0a.l0a2cAb2cAc0a.j0a2cAc0a2aAa2aAb0a.j0a2bAa2aAb0b2aAc0a.i0b2cAb0a.a0a2bAb0a.h0a1a2aAa2aAb0a.a0a2bAb0a.h0a1a3a2bAb0a.a0a1a3a2bAa0a.h0a3b"
      "2aAa2a0a.b0a3d0a.i0a3c1a0b.b0a1a3d0a.h0a1a3d0a.c0a1a3bFa0a.i0a1a3b7a0a.d0bFa7a0a.j0bFa0a.g0b.m0a.q" },
    { 32, 30, 0, 2,
      ".l0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.x0a1a0a3bFa0a3a0a.v0a3eFa0a3a0c.s0a1a3i0a8a0a.r0a3j0c.p0c3e0c3d0a.o0a2c0a1a3f0d.o0a2c8b0r.i0a2a8a2cAa2aAa2aAi"
      "3cFa0a.i0b2aAa2a8aAa2cAa2aAa2aAa2c3c0a.k0b2aAa2a8a0c2f0c3bFa0a.i0bBb0bBa0b.a0f.c0c.i0a2b0eAb0a.s0b2dAa2aAa2aAa2aAa0a.p0b2cAa2aAa2b0a2bAc0a.n0a1a2cAd0c"
      "2cAb0a.m0a1a3a2bAa2aAa0b.c0a2aAa2aAb0a.l0a3c2c0a.f0a2aAa2aAa0a.l0a3c1a0b.h0a2aAc0a.k0a1a3c0a.j0a2aAb0a.l0a1a3b0a.i0a1a3a2aAa0a.m0aFa7a0a.i0a3c1a0a.mFa"
      "7a0a.j0a3d0a.n0a.k0a1a3c0a.z.a0a1a3aFa7a0a.z.a0cFa0a.z.d0a.j" },
    { 24, 34, 0, 0,
      ".f0d.a0e.a0d.h0a3aFa0a3a0a3e0a3b1a3a0a.g0a3a0a3n0a.f0a3aFa0a3aFc3aFc3b0b1a0a.f0a3b0a3aFa0aFa3aFa0aFa3b0a.a0a.g0d3i0a.j0a2a0b3i0a.j0a2aAa0b3b0b8a3c0a.j"
      "0a2aAa0b3b0c3a0a3a0a.k0a2aAa0a3a0a3c0a3a0a.l0a2aAa2a0a3a0c3a0a.n0a2b8a0a3c0a2a0a.m0b2aAa2a0c2aAb0a.m0a2bAg0b.l0a2aAa2aAd2aAc0a.k0a2bAa2aAc2bAc0a.j0j2b"
      "Ab0a.i0bBb0bBb0a.a0a8a2aAa0a.i0i.a0a7a3c0a.h0a2bAa2aAb8a0a.b0b3b0a.h0a2cAb2aAb0a.b0a7aFa0a.h0a2bAa2bAa2aAb0a.b0b.h0a2bAa2b0a2cAb0a.k0a2cAa0a.a0a2aAa2a"
      "Aa0a.k0a2bAb0a.b0a2aAa2aAa0a.j0a2cAa0a.b0a2bAb0a.j0a2bAb0a.c1a3a2aAa0a.j0a2aAa2aAa.c0a3c1a0a.j0a2bAa1a0a.b0a3e0a.i0a2a3c0a.b0a1a3a1a3aFa7a0a.g0a3e0a.c"
      "0eFa0a.g0aFa3c1a0a.h0a.h0a7aFa1a0b.s0d.m" },
    { 32, 29, 0, 2,
      ".i0c.a0e.a0d.q0a1a3b0a3e0a3b1a3a0a.o0a3p0a.m0a1a0b1a3aFc3aFc3b0b1a0a.m0b.b0a3aFa0aFa3aFa0aFa3b0a.a0a.r0a3i0a.u0a3i0a.v0a3b0b8a3c0g.p0a3b0c3a0a3a0a2aAb"
      "3c0a.o0a3a0a3c0a3a0a2aAa2aAa0a3c0a.n0b3a0c3a0a2aAa2aAa0cFa0aFa0a.l0a2b0a3c0a2c0b.c0a.a0a.m0a2aAb0c2c0a.u0a2bAb2d0b.u0a2aAb2aBa0bBb0a.u0a2bAa2a0eAa0a.t"
      "0a2aAa2a0aAf2a0a.t0a2aAa0a2aAa2aAa2aAb0a.t0aAa0b2dAa2aAa2a0a.r0a2a8a3b0c2bAc0a.r0a2a0a3b7a0d2aAa2b0a.q0a2a0aFa0c.b0a2bAa2a0a.q0a2b0b.e0a1a3a2aAa0a.o0a"
      "2bAa1a0a.e0a3c1a0a.o0a2a3c0a.e0a3e0a.m0a3e0a.e0a1a3a1a3aFa7a0a.l0aFa3c1a0a.f0eFa0a.l0a7aFa1a0b.l0a.n0c.t" },
    { 24, 32, 8, 0,
      ".m0a.a0c.r0a1a0a1a3b0a.p0c1a3d0d.k0a1a3d0dFa3a0b.i0a1a0aFa3b0a3a0a.a0a3c0a.g0c3a0aFa3e0b3c0a.f0a8a0a3j0bAa0a.g0c3j0a2aAa0a.d0a.b0a1a3c0c3e2aAb0a.c0aFa"
      "0b.a0d3g0aAb0a.d0a3c0a.a1a3d0eAb0a.e0a3bFa0d2bAg0a.f0a3a7a0a2aAl0a.g0a2bAa2aAa2aAa2aAa2aAc0b.i0a2fAa2aAc0a.l0c8c2aAc0a.o0bBa0f.n0a2a0dBb0a.n0a2aAa2aAa"
      "0d.n0a2cAd2a0a.n0a2bAa2aAa2a0b.n0a2bAa2aAa2a0a.p0a2cAb0a.r0a2aAa2aAa0a.r0a2bAb0a.r0a2c3a0a.r0a8a1a3c0a.p0a1a3e0a.o0aFa3d1a0a.o0aFa0a1a3b0b.q0a.a0c.z.o" },
    { 24, 31, 0, 1,
      ".s0a.w3a0a.o0a.f3b0a.m0a1a.f0b.m0a1a0a.f0a.l0c3a0a.f3a0a.j0a8a0a3c.f3b0a.i0c3c.f3b0a.i0a1a3c0a.f3b0a.j0d3a.a0d.a3a0a.e0g1a3c0a3aAc0c.d0aFa3bAb2bAa2a0c"
      "2aAa2aAd0a.c0a8a3c2f0c2cAa2aAb0a.c0aFa3a0a2b0d.c0a2cAa2aAa0a.d0b.a0b.h0b2bAb0a.q0cAa2aAa0a.p0bBa0e.p0eBb0a.o0a2aAa2aAa0d.o0a2bAa2d0a.n0a2bAa2c0b.o0a2a"
      "Aa2aAa2a0a.q0a2bAa2a0b.r0a2bAa2aAa0a.r0a2bAa2a1a0a.r0a2a3d0a.q0a1a3c1a0a.p0a1a3d0a.p0aFa3c1a0a.q0aFa0d.s0a.h" },
    { 32, 32, -8, 0,
      ".o0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.q0b.e0a1a0a3bFa0a3a0a.c0a.k0a3aFa0a.c0a3eFa0a3a0d3a0a.j0a3b0a.b0a1a3i0a8a0a3a0a.j0a3aFa0a.b0a3j0c3a0a.j0a3b0a"
      ".b0a3e0c3d0b.l0a8a0b.b0a1a3f0d.n0a2a0aAa0a.b0e3d0a.p0a2aAb0c8b2b0d.r0a2aAe2bAd0a.s0a2aAa2aAa2aAg0a.s0b2dAa2aAd0a.u0d2aAa2aAb0b.w0a2c0cBa0b.w0cBb0bAa0a"
      ".w0eAc0a.x0a2dAc0a.x0b2aAa2aAb0a.z0a2cAb0a.z0a2aAa2aAa0a.z0a2bAb0a.y0b2aAa2aAa0a.x0a1a3a2bAa0a.x0a3d8a0a.y0a1a3d1a0a.y0b3e0a.z0b1aFb0a.z.b0bFa0a.z.d0a"
      ".e" },
    { 32, 32, 8, 0,
      ".h0c.a0a.z0a1a3b0a3a0a.x0a1a3d0c.x0c3e0a.x0a1a0a3bFa0a3a0a.v0a3eFa0a3a0c.s0a1a3i0a8a0a.r0a3j0c.r0a3e0c3d0a.s0a1a3f0d.t0f1a3d0h.l0a2bAm3cFa0a.k0a2aAc2a"
      "Aa2aAa2g3bFa0a.k0a2bAb8a2d0j.l0a8a2d8b0b.v0b2cAa2a0a.x0a3a0e.y0dBb0a.y0a8a0e.y0a8a2bAa2aAa0a.y0a8a2bAa2aAa0a.x0b2a0a2aAb0a.y0b2cAa0a.x0a2bAa2aAb0a.w0a"
      "1aAb2aAa2a0a.w0a3c1a2b0a.x0a1a3d0a.z0a3d1a0a.z0a1a3c0a.z.a0b1a3aFa0a.z.b0bFa0a.z.d0a.t" },
    { 24, 32, 0, 0,
      ".m0c.m0c.a0d1a3b.k0b3b1a0a3e0a3a.j0a3b0a3cFb3aFb0a.j0a3bFa0b3bFa0a3aFa0a3a0a.c0a.e0a3aFa0b.a0a3g0a.b0a3a0a.e0d.a0a3h0a.a0aFa0a.e0a2aAa0a.a0a3e0b8a3a0b"
      "3a0a.e0a2aAb0b1a3a0a3b0c3a0a.a0a.g0a2aAa0c3b0a3d0a.j0a2aAb2a0a1a3b0d.l0a2aAd8a0a3c0a.m0a2aAa2aAc0cAa.m0a2bAa2aAf0a.m0a2dAa2aAc0a.n0c2bAa2a0c.o0a2bAa0c"
      "Ba0b.o0cBb0d.p0dAa2aAa0a.q0a2cAc0a.q0a2aAa2aAb0a.r0a2aAa2aAb0a.r0a2aAa2aAa0a.r0a2bAb0a.q0b2aAa2aAa0a.p0a1a3a2bAa0a.p0a3d8a0a.q0a1a3d1a0a.q0b3e0a.r0b1a"
      "Fb0a.t0bFa0a.v0a.e" },
    { 24, 29, 0, 3,
      ".l0c.l0d.a0d1a3b.d0a.f0a1a3b1a0a3e0a3a.c0a3a0a.e0a3a0a3cFb3aFb0b.c0aFa0a.f0a.a0a3bFa0a3aFa0a3a0a.c0a3a0a.i0a3g0a.d0a.j0a3h0a.n0a3e0b8a3a0a.m0a1a3a0a3b"
      "0c3a0a.n0a3b0a3d0a.o0a1a3b0dAa.n0a2b0b3c0aAa.m0a2aAa2aAa2a0cAb.m0aAa2cAa2aAc0a.m0a2aAa2a0a2aAa2a0bBa0b.k0a2bAa0cBb0bAb0a.j0a2aAb0e2cAb0a.i0a2bAa0a.a0a"
      "2eAb0a.j0a2aAa0a.b0a2b0a2bAb0a.i0a2aAa0a.c0b2bAc0a.i0a2aAb0a.c0a2aAa2aAa0a.j0a2a3b0a.b0a2cAa0a.l0a3c0a1a3a2bAa2a0a.l0a3bFa0a3c8a2a0a.m0a7a0b1a3d1a0a.n"
      "0a.b0b3e0a.r0b1aFb0a.t0bFa0a.v0a.f" },
    { 24, 32, 8, 0,
      ".m0b.a0b.q0b1a3a0a3b0a.o0a3e0a3b0c.k0a1a0a3d0dFa3a0a.i0aFa0a1a3b0a3a0a.b0a3c0a.g0bFa0a3b0b3b0a.a0a3c0a.g1a3c0c3c0a.a0a2aAa0a.h3j0a.a0a2aAa0a.d0a.c3a0b"
      "3f0a.a0a2aAb0a.c0aFa0b.a0a3g0c2aAb0a.d0a3c0a1a3c0e2bAb0a.e0a3bFa0d2bAg0a.f0a3b0a2bAa2aAi0a.g0a2cAa2aAa2aAa2aAd0b.i0a2aAa2eAd0a.l0c8c2bAa0b.o0bBa0bBb0a"
      ".o0a2a0g.n0a2cAc2a0a.n0a2cAd2a0a.n0a2bAa2aAa2a0b.n0a2dAa2a0a.p0a2cAa2a0a.r0a2cAa0a.r0a2bAb0a.r0a2cAa0a.r0a2c3a0a.r0a8a1a3c0a.p0a1a3e0a.o0aFa3d1a0a.o0a"
      "Fa0a1a3b0b.q0a.a0c.q" },
    { 24, 29, 8, 3,
      ".o0b.a0b.h0a.h0b1a3a0a3b0a.f0aFa0a.f0a3e0a3b0a.e0a3aFa0a.d0a1a0a3d0c.f0a3b0a.c0aFa0a1a3b0a3a0a.h0a3b0a.a0cFa0a3b0b3b0a.h0a2aAa0b1a3c0c3c0a.h0a2aAb0a3j"
      "0a.h0b2bAa3a0b3f0a.j0a2aAa2aAa3g0a.k0a2bAd3a0d.m0a2bAa2aAc2aAa2a0a.l0a2cAc2aAa2aAa2a0a.l0a2aAa2aAa2aAa2aAa2aAa0a.l0aBa0aAa2c8a2aAb0a.k0eBb0a8a2bAa0a.j"
      "0a2b0g2aAb0a.i0a2bAa2aAa2aAb0bAc0a.h0a2bAa2aAc2a0a.a0a2aAa0a.i0a2cAb2a0b.b0a2aAa0a.j0a2aAa2a0c.c0a2aAa0a.k0a2aAa2aAa0a.b0a3a0a8a0a.k0a2c1a0a.b0a3b0a.l"
      "0a8a1a3c0a.a0a7a3a0a.k0b1a3d0a.b0aFa0a.k0aFa3c1a0a.d0a.k0aFa0a1a3a0b.r0a.a0b.z.n" },
    // ---- skin 5: council elder ----
    { 24, 32, 0, 0,
      ".i0f.q0aFf0a.o0aFh0a.n0aFh0a.n0a7cFa7bFa7a0a.n0a7cFe0a.n0a7aFa7aFa7d0a.n0a8a7eFa7b0a.n0b7g0a.m0a4b0a7f0a.l0a4bCb0a7e0a.l0a4aCd0a7d0a.k0a4bCd0a7d0a.k0a"
      "4aCc4aCb0a7c0a.k0a4aCc0a4aCa0a7b0a.l0a4aCc0a4aCb0a7aCa.l0a4bCa0a8a4aCc7aCa0a.k0a4bCc0aCc4a0b.k0a4cCa0bCc0aFa0a.k0a4cFc4aCb0a7a0a.l0a4a0a7aFb4aCb0c.l0a"
      "4b0c4aCb0b.n0a4a0b4bCc0a.n0b4cCb4aCa0a.n0a4a0a4bCb4aCa0a.n0a4a0a4bCb4aCa0b.m0a4a0a4bCb4aCb0a.l0a4b0a4aCc4aCb0b.k0a4a0a4bCc4bCb0a.j0a4b0a4aCc4dFa0a.i0a"
      "4b0a4aCb4bFb6b.k4b0a4e6c.i" },
    { 24, 30, 0, 1,
      ".m0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0a.m0a7eFd0a.m0a7cFa7aFa7c0a.m0a7a8aFa7eFa7a0a.m0c7g0a.l0a4c0b7e0a.k0a4dCa0a7e0a.k4cCd0a7d0a.j0a4bCe0a7c0a.k0a"
      "4bCa0a4aCb0a7c0a.k0a4aCb0a4aCb0a7b0a.l0a4aCb0b4aCa0a7aCa0a.l0a4aCd0c7aFa0a.l0a4bCcFb0bFa0a.l0a4bCa0aFc0aCa0a.n0a4b0a7c0aCa0a.n0a4b0dCb0a.l0b4a0a4a0a4a"
      "Cd0a.k0a4c0b4bCd0a.j0a4b0b4aCa4aCb4aCa0a.k0a4a0a6a0a4bCb4b0a.l0c6aFb0a4c0a.l0a6aFa0a6aFc0c.m0a6aFb0a6aFa7a0a.o0a6bFb0c.q0a6f0a.j" },
    { 24, 30, 0, 2,
      ".k0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7dFa7bFa7a0a.m0a7dFe0a.m0a7bFa7aFb7c0a.m0a7b8a7dFa7a0a.m0d7g0a.k0a4d0b7e0a.i0b4cCc0a7e0a.h0a4cCf0a7d0a.g0a4bCd4bCb0a7d"
      "0a.g0a4aCb4b0a4aCc0a7c0a.g0a4bCb0a4cCc0a7cFa0a.f0a4bCd4bCc0a7cFa0a.g0a4b7a0aFa4bCc0a7a0aCb0a.g0a4b7aFb4aCd0aCc0a.h0a4b0a4dCb0e.h0e4cCc0a.k0a4b0b4a0a4c"
      "Cc0a.j0a4e0a4dCc0a.i0a4f0a4cCd0a.h0a6a4b0a4c0a4aCa4aCc0a.h0a6a4c0b4a0b4aCd0a.i0a6aFb7a0b4a0a4bCb0a.k0a6b0b4a0a4cCb0b.k0c.a0a4cCbFb7a0a.m0a4dFe7a0a.m0b"
      "6h0a.d" },
    { 24, 32, 0, 0,
      ".h0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0a.m0a7eFd0a.m0a7cFa7aFa7c0a.m0a7b8a7eFa7a0a.m0c7g0a.l0a4c0b7e0a.k0a4dCa4a7e0a.k0a4cCc0a7d0a.j0a4cCd0a7c0a.k0a"
      "4bCb0aCb0a7c0a.k0a4bCb0a4aCa0a7b0b.k0a4bCb0a4aCa0a7a0aCa0a.k0a4bCc0a4aCa0aCb0a.k0a4bCd0cCa0a.l0a4bCb0bFb0c.l0a4bCa0a7aFc0c.m0a4b0b7c0aCa0a.m0a4d0dCa0a"
      ".n0a4b0a4bCb0a.l0f4bCc0a.k0a6a4a0b4cCc0a.l0a6a4eCc0a.n0a4aCa4bCd0a.n6a4bCe0a.o6aFa0a4bCa0b.p6aFb0b7a0a.r6aFe0a.r6e0a.m" },
    { 24, 29, 0, 2,
      ".j0g.p0aFg0a.n0a7aFh0a.m0a7aFh0a.m0a7gFa7a0a.m0a7gFb0a.m0a7eFa7aFa7a0a.m0a7j0a.k0c7d0a7d0a.j0a4gCa7d0a.i0a4hCb7c0a.h0a4iCb7c0c.f0a4gCd0a7b0aFb0a.e0a4b"
      "0b4bCa4bCc7bCa7aFa0a.f4c0a4fCb0aCc7a0a.g4b0a4bCa4a0a4bCd4b0a.i0a4bCa4a0a4cCc4b0a.i0a4bCb4a0a4g0a.h0a4cCc4a0b4d0a.i0a4bCf0e.i0a4cCf0a.k0b4dCb0a4aCc0a.i"
      "0a4eCc0a4aCc0a.h0a4cCe4dCb0a.h0a4cCe0a4cCb0a.i0a4aCc0c4dCb0b.h0a6aCbFa0a4fCbFb0a.h0a6aFb0c4cCbFc7a0a.h0c.c0a6h0a.c" },
    { 24, 31, 0, 0,
      ".f0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0a.m0a7eFd0a.m0a7cFa7aFa7c0a.b0c.h0a7b8a7eFa7a0bCc0a.h0c7g0aCbFc0a.e0b4c0b7e0aCbFa7aFb0a.c0a4cCd7e0a4aCa0cFa0a"
      ".b0a4bCa4bCc0a7d0a4aCb4a0b.c0a4bCa0a4aCc0a7d0b4c0a.c0a4bCb0a4bCb0a7d0a.a0c.d0a4bCb4a0a4aCb4a0a7b0b.h0a4cCa4a0a4aCc0a7b0aCa0a.g0a4a0bFb0a4aCd0a7aCb0a.g"
      "0b7aFa7b0a4aCe0aCb0a.g0bFb0c4aCa4aCa4aCa4aCb0a.g0d4a0a4bCa4aCa4aCa4aCc0a.f0a4c0b4aCb4aCa0a4aCa4aCb0a.g0d4bCb4aCa0a4aCa4aCb0a.i0b4bCb4aCa0a4a0a4aCb0a.f"
      "0d4bCc4aCa0a4a0a4aCb0a.f0a4eCa4aCa4aCa0a4a0a4aCa4a0a.g0a4cCa4aCa4aCa0a4a0a4aCb4a.h0a6aCb0a4aCa4aCa0a6a0aCb4a0a.h0a6a0bCb4aCa0a4a6aFa4c0a.h0a6aFaCa4bCa"
      "0a4a.a0a6aFc0a.i0a6aFc0a.d0a6c0a.i0a6d0a.p" },
    { 24, 31, 0, 0,
      ".g0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7dFa7bFa7a0a.m0a7dFe0a.m0a7bFa7aFa7d0a.m0a7a8a7eFa7b0a.k0e7g0a.i0b4e0a7f0c.f0a4bCe0a7f0aCb0a.d0a4bCb4cCb0a7f0aFb0a.c0a"
      "Fd0a4cCb0b7d0bFb0a.b0aFa7b0aCa0a4bCd0b7b0aCa0aFa0a.b0aFa0cCa0b4bCd4a0b4b0b.c0dCa0a.a0a4bCd4a0a4b0a.e0a4c0a.a0a4cCd4a0c.g0c.b0a4bCa4aCd4a0a.h0b.b0b4bCf"
      "4a0a.l0a4cCc4aCc0a.l0a4cCc4aCc0a.h0b.a0a4cCa4aCa0a4bCc0a.f0a4b0a4bCb4aCb0a4bCc0a.f0a4cCb4bCb4a0a4bCc0a.f0a6a4dCc4a0a4bCa4aCb0a.f0a6aFa4aCc4b0a4cCa4aCa"
      "0a.g0a6aFa4c0c4cCa4aCb0a.h0a6aFc0a.b0b4cCa0a.i0a6bFa7a0a.c0a6a4aCb0a.j0d.d0a6aFc0a.s0a6c0a.h" },
    { 24, 31, 0, 0,
      ".j0f.q0aFf0a.o0aFh0a.m0aFi0a.m0a7cFf0a.m0a7dFa7bFa7a0a.m0a7bFa7aFe0a.l0b7dFa7d0a.k0a4c8a7eFa7b0a.g0c4d0b7g0a.f0aFc0b4aCc0a7f0b.d0a7aFb8aCa0a4cCa0a7f0a"
      "Ca0a.c0a7a0cCb4a8a4aCb0a7e0aCa0a.c0a4a0c4aCa0b4bCa0a7d0aCc0a.b0a4dCa0a.a0a4bCb0a7c0a4aCa7a0a.c0a4aCb0a.b0a4bCb0a7c0a4a7aFb0a.c0c.c0a4aCd0a7a0cFa7aFa7a"
      "0a.c0b.b0a4bCe0c4b0b7a0a.b0a4b0b4bCc4aCd0b4aCa0b.b0a4b0a4cCb4aCa4bCd0c.d0a4dCd4aCa4bCd0a.f0a4cCe4aCa4bCa4aCb0a.f0a4bCc4aCb4aCa4a0a4bCb0b.f0a4bCa4aCb4a"
      "Ca4b0a4bCc0a.f0a6a4h0aCa4bCc0a.f0a6aFc0a4b0bCb4cCb0a.f0a6aFb7a0c.a0a4aCa4cCb0a.g0a6b0a.e0a4b6a4aCb0a.q0b6aFaCb0a.r0a6aFc0a.s0a6b7a0a.d" },
    { 24, 32, 0, 0,
      ".i0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7aFa7bFa7d0a.m0aFe7d0a.m0a7dFa7aFa7b0a.l0a7bFa7e8a7a0a.l0a7g0c.m0a7f0aCc0a.l0a7e0a4bCc0a.k0a7d0a4dCb0a.l0a7c0a4dCc0a.k"
      "0a7c4b8a4cCb0a.k0a7c4a8a0a4cCb0a.k0a7b0a4a8a0a4cCb0a.j0a4a8a7a4b8b0a4aCc0a.j0a4a8a0a4b8a4cCc0a.j0a4aFa4c8a0a4aCc0a.k0aFa0a4cFcCc0a.k0a7a0a4bCaFb7a0aCa"
      "0a.m0b4bCa0cCb0a.m0a4cCb0bCa0a.n0a4a8a4aCd0b.n0a4a8a4bCd0a.m0b4a8a4bCd0a.m0a4b8a4bCd0a.l0b4b8a4cCd0a.k0a4b8b4cCd0a.k0aFa8d4dCc0a.j0a6cFb8b4cCc0a.m6c8c"
      "4bCb0a.d" },
    { 24, 30, 0, 1,
      ".d0g.p0aFg0a.n0aFi0a.m0aFi0a.m0aFa7bFa7e0a.m0aFd7e0a.m0a7cFa7aFa7c0a.l0a7aFa7e8a7b0a.l0a7g0c.m0a7e0bCc0a.l0a7e0a4aCd0a.k0a7d0a4dCb0a.l0a7c0a4eCb0a.k0a"
      "7c0a4b8a0a4aCb0a.l0a7b0a4b8a0a4bCa0a.l0a4a7a0a4a8a0b4bCa0a.l0aFa7a0c4dCa0a.l0aFa0bFb4cCb0a.m0a4a0aFc0a4aCb0a.m0a4a0a7c0aCb0b.m0a4b0dCb0aCa0a.l0a4dCa0a"
      "Ca0aCb0a.l0a4dCb0bCa4aCa0a.l0a8a4cCa4aCb0aCb0a.l0bCe0a6a0aCa0a.n0dFb6a0c.p0aFc6a0aFa6a0a.o0a7aFa6a0aFb6a0a.p0cFb6b0a.o0a6f0a.f" },
    { 24, 30, 0, 2,
      ".f0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7aFa7bFa7d0a.m0aFe7d0a.m0a7cFb7aFa7b0a.m0a7aFa7d8a7b0a.l0a7g0bCb0b.j0a7e0bCf0a.i0a7e0a4cCe0a.h0a7d0a4fCd0a.g0a7d0a4c8a"
      "4dCc0a.g0a7c0a4c8a0a8a4cCb0a.f0aFa7c0a4d8a0a4cCb0a.f0aFa7c0a4e0b4bCb0a.f0a4b0a7a0a4cCa0aFa0bCc0a.g0a4c0a4cCa0aFb7aCb0a.i0d4cCb0cCb0a.l0a4dCa0aCc0c.j0a"
      "4dCc0cCc0a.i0a4cCd0a4aCd0a.h0a4dCc0a4aCb4aCb0a.h0a4cCc0a4c0a4aCa6a0a.h0a4cCb0b4a0b4bCa6a0a.i0a4bCb0a4a0b7aFb6a0a.i0b4cCb0a4a0b6b0a.i0a7aFb4cCb0a.a0c.i"
      "0a7aFe4d0a.l0a6h0b.i" },
    { 24, 32, 0, 0,
      ".i0g.p0aFg0a.n0aFi0a.m0aFi0a.m0aFa7bFa7e0a.m0aFd7e0a.m0a7cFa7aFa7c0a.l0a7aFa7e8a7b0a.l0a7g0c.m0a7e0bCb0a.m0a7e4bCc0a.l0a7d0a4cCc0a.l0a7c0a4dCb0a.l0a7c"
      "0a4b0a4bCb0a.k0b7b0a4a8a0a4bCb0a.k0a4a7b0a4a8a0a4bCb0a.k0a4a8a7a4a8a0a4cCb0a.l0a4a0c4dCb0a.l0cFb0b4bCb0a.l0cFc7a0a4aCb0a.l0a4a0a7c0bCb0a.m0a4a0dCc0b.n"
      "0a4bCb0d.o0a4cCd4a0c.m0a4cCf6a0a.m0a4cCe6a0a.m0b4cCb4aCa0b.n0c4cCb6a0a.p0b4b0aFa6a0a.p0a7a0bFb6a0a.o0aFe6a0a.p0a6e0a.d" },
    { 24, 29, 0, 2,
      ".g0h.o0aFg0b.m0aFi0a.m0aFi0a.m0a7aFa7g0a.m0aFb7g0a.m0a7aFa7aFa7e0a.l0a7j0a.l0a7d0a7e0b.k0a7d0bCf0a.j0a7c0aCi0a.g0c7c4bCi0a.e0aFb0a7b0a4bCe4aCc0a.e0aFa"
      "7a4a0b4cCe0bCb0a.e0a7a4c0a4bCb4aCc0a4aCa0a.f0a4fCb0a4bCb0c.g0a4eCb4a0a4bCb0a.i0a4bCc4b0a4cCc0a.i0a4d0c4cCc0a.j0d.a0a4dCd0a.m0a4fCd0b.k0a4c0a4bCf0b.h0a"
      "4d0a4cCg0a.g0a4cCa4aCa4eCc0a.h0a4cCb0a4eCc0a.g0b4cCc0c4cCa0a.g0aFb4dCd0aFa4b6a0a.f0a7aFc4e0cFb6a0a.g0a6h0a.c0c.e" },
    { 24, 31, 0, 0,
      ".k0g.p0aFg0a.n0aFi0a.m0aFi0a.m0aFa7bFa7e0a.m0aFd7e0a.h0c.b0a7cFa7aFa7c0a.g0a4aCb0b7aFa7e8a7b0a.f0aFcCb0a7g0d.e0aFb7aFaCb0a7e0bCc0b.d0aFa0cCa4a0a7e0aCf"
      "0a.d0b4d0a7d0a4aCd4aCb0a.d0a4c0b7d0aCd0a4aCb0a.e0c.a0a7d0aCc4a0a4bCb0a.i0a7b0aCc4a0b4bCb0a.i0a7b0aCc4a0b4aCc0a.h0a4a7a0aCd4a0aFb0bCa0a.g0a4b0aCa4aCc4a"
      "0a7bFa7a0b.g0a4cCa4aCa4aCa4a0cFb0b.g0a4aCa4aCa4aCa4aCb4a0a4a0d.f0a4cCa4a0a4aCc4a0b4bCa0a.f0a4cCa4a0a4aCa4aCb4a0d.g0a4e0a4aCe0b.i0a4c0a4a0a4aCb4aCc0d.f"
      "0a4aCa4a0a4a0a4bCa4bCe0a.g4aCb4a0a4a0a4aCb4bCc0a.h0a4aCb0a6a0a4bCa4a0a4b6a0a.h0a4cFa6a4a0a4bCb0b6a0a.h0aFc6a0a.a4a0a4cCaFa6a.i0a6c0a.d0aFc6a0a.r0a6d0a"
      ".b" },
    { 24, 31, 0, 0,
      ".j0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7aFa7bFa7d0a.m0aFe7d0a.m0a7dFa7aFa7b0a.l0a7bFa7e8a7a0a.l0a7g0e.i0c7f0aCe0b.f0aCb0a7f0aCg0a.d0aFbCa0a7e0aCc4bCd0a.b0aFb"
      "0b7d0bCc4b0aFd0a.b0aFa0aCa0a7b0b4aCc4b0a4a0a7bFa0a.c0b4b0b4bCd4a0b4a0cFa0a.e0a4b0a4bCd4a0a.a0a4a0d.f0c4aCe4b0a.a0a4bCa0a.h0a4aCb4aCc4a0a.b0c.h0a4bCa4b"
      "Cc4a0b.l0a4bCa4bCc4b0a.k0b4aCb4bCa4aCb4a0d.h0a4bCb4cCa4aCc0a4aCa0a.g0a4cCa4a0a4bCa4bCb0aCb0a.f0a4cCa4a0a4cCb4bCb4a0a.f0a4bCa4aCa4a0a4dCb4b6a0a.g0a4aCa"
      "4aCb4a0a4fFa6a0a.g0a4bCa4aCa4b.b0a4cFa6a0a.h0a4aCa4b0a.c0aFc6a0a.i0a4c6a0a.c0a7aFa6b.j0aFc6a0a.r0a6c0a.k" },
    { 24, 31, 0, 0,
      ".h0f.q0aFf0a.o0aFh0a.n0aFi0a.m0aFf7c0a.m0a7aFa7bFa7d0a.m0aFe7aFa7b0a.m0a7dFa7d0a.l0a7bFa7e8aCb0b.j0a7g0bCd0c.g0a7f0aCd0bFc0a.e0b7f0aCb4b0a4a8aFbCa0a.c"
      "0aCa0a7e0aCb4b0a4b0cCa0a.b0aCc0a7d0aCb4a0b4aCa0cCa0a.b0a7aCa4a0a7c0aCc4a0a.a0a4aCd0a.a0aFb7a4a0a7c0aCc4a0a.b0a4c0a.a0a7aFa7aFa4b0a7a0aCd4a0a.c0c.b0a7a"
      "0bCa4a0a4a0a4aCb4aCb4a0a.b0b.d0b4b0b4bCc4aCc4a0b4aCa0a.e0c4cCa4aCa4aCa4aCd0aCb0a.f0a4bCb4aCa4aCa4bCf0a.f0a4bCb4aCa4aCa4cCe0a.f0a4bCb4aCa4bCa4eCa4a0a.e"
      "0a4cCb4aCa4cCd4b0a.f0a4cCb4a0aCa4fCa6a0a.f0a4bCa4aCa4b0b4b0aFc6a0a.f0a4bCa4aCa4b0a.a0c7aFb6a0a.f0a4bCa6a4b0a.e0a6b0a.g0a4bFa6a0b.q0aFc6a0a.r0a7a6b0a.o" },
    { 24, 30, 0, 2,
      ".i0g.p0aFg0a.n0a7aFa7bFa7bFb0a.m0a7aFg7a0a.m0a7aFg7a0a.m0a7aFa7eFa7a0a.m0a7dFb7c0a.m0b8a7f0a.m0a4b0a7fCa0a.k0a4bCa0a8a7d8aCb0a.i0a4bCc0a7d0aCc0a.h0a4a"
      "Cd0a7d0aCc0a.h0a4aCb8aCb0a7c8a4aCc0a.g0a4aCb0a4aCa0a7b0a4a8aCc0a.f0a4bCb0a4aCa0a7a0a4a0a4aCd0a.d0a4aCc4a0a4bCa0aCa4a0a4aCd0a.d0a4bCc0a4bCc4a0bCa4cCa0a"
      ".c0a4dCa0a4bCc4b0a4bFb0b.d0c4aCa0a4aCe4a0a4a0aFb0a.e0aFb0a4a0a4aCe4a0a4b0b.g0d4bCe4a0c.l0a4bCb4aCc4a0a.l0a4bCc4aCd0a.l0a4bCa4aCa4aCd0a.l0a4bCa4aCa4aCa"
      "4aCb0a.k0a4cCa4aCa4aCa4aCc0a.j0a4bCb4aCa4cCc0a.i0b4f8a4dCb0a.h0a4cFc4a8a4aFc4aCa0a.i0b6e0b6d0a.e" },
    { 24, 32, 0, 0,
      ".j0e.r0aFe0a.p0aFg0a.o0aFg0a.n0a7aFa7bFa7bFa0a.n0a7aFg7a0a.m0a7aFa7eFa7a0a.m0a7i0a.n0a7cFb7b0a.n0b7g0a.m0a4b0a8a7d8a0b.k0a4bCa4a0a7d0aCb0a.i0a4bCc0a7d"
      "0aCc0a.h0a4aCd8a7d8aCc0a.h0a4aCb8aCb0a7c4bCc0a.g0a4aCb0a4aCa0a7b4a0a8aCc0a.f0a4bCb0a4b8a7b4a0a4aCd0a.d0a4aCc4a0a4bCa7a0a4a0a4aCd0a.d0a4bCc0a4bCa4aCa4a"
      "0bCa4cCa0a.c0a4dCa0a4bCc4b0a4bFb0b.d0c4aCa0a4aCe4a0a4a0aFb0a.e0aFb0a4a0a4aCe4a0a4b0b.g0d4bCe4a0c.l0a4bCb4aCc4a0a.l0a4bCc4aCd0a.l0a4bCa4aCa4aCd0a.l0a4b"
      "Ca4aCa4aCa4aCb0a.k0a4cCa4aCa4aCa4aCc0a.j0a4bCb4aCa4cCc0a.i0b4f8a4dCb0a.h0a4cFc4a8a4aFc4aCa0a.i0b6e0b6d0a.e" },
    { 24, 32, 0, 0,
      ".z.g0e.f0b.j0aFe0a.d0aFb0a.h0aFg0a.b0bFa0a.i0aFg0a.a0a4aFc0a.g0a7aFa7bFa7bFa0a.a0a4a0a7b0a.g0a7aFg7a0b4aCa0c.g0a7aFa7eFa7a0a4bCc0a.g0a7i0a4aCa4aCb0a.h"
      "0a7cFb7b0a4aCa4c0a.h0b7g4aCb4a0b.h0a4b0a7fCb4b0a.h0a4bCa0a7fCa4b0a.i0a4aCc0a7d0a4b0a.i0a4aCd0a7d0a4a0a.j0a4aCb8aCb0a7b0a8a4a0a.i0a4bCb0a4aCa0a7b0a4b0a"
      ".i0a4aCc0a4b0a7a0a4a0a4a0a.h0aCc4b.a0a4b0aCc4b0a.f0a4bCc4a.a0a4cCd4a0a.f0a4dCa4a.a0a4bCe0a4a0a.e0d4aCa0a.a4cCb4aCc4a0a.f0aFb0a4a0b4cCb4aCd4a0a.f0d.a0a"
      "4bCb4bCe0a.j0a4bCa4aCa4cCa4aCc0a.i0a4bCa4aCa4dCa4aCb0a.h0a4bCa4aCa4bCa4bCb4aCb0a.f0a4cCa4aCa4a8a4aCa4bCa4bCa0a.f0a4bCa4bCa8a4fCa4aCb0a.d0a4f0a4a8a4a8a"
      "4fCa0a.d0a4bFd0a.c4c0aFd0a.e0a6f0a.e0a6e0a" },
    { 24, 20, 0, 12,
      ".z.h0e.r0aFe0a.p0aFg0a.k0eFg0a.j0a4a0aFb0aFa7bFa7bFa0a.i0bCa0aFb0aFg7a0b.f0a4bCa0a7b0a7aFa7dFa7a0aCa0c.c0a4aCa4b0b8a7hCa4a0bCa0a.b0a8a4cCa0a8a7cFb7b0a"
      "4a0aFb0b.c0c4c0a8a7f4a0bFb0b.e0d8b7f8b0a7b0b.d0a4e0a8a7d0aCb0cCa0a.c0a4bCc4a0a8a7c8aCd0a4a0a.c0a4cCb4aCa0a7d4bCd0a.d0a4bCb4aCa4a8a7c0aCa4bCd0a.c0a4bCb"
      "4aCa4b7b0a4bCa4e0a.b0a4fCa4a0a7a8a0a4f7aFb0a.a0a7aFb7a4a6a0a.a0a7a0a.b0b6f0a.a0a6e.c0b.m" },
    { 24, 28, 0, 4,
      ".i0e.r0aFe0a.p0aFg0a.o0aFg0a.n0a7aFa7bFa7bFa0a.n0a7aFb8aFb8aFa7a0a.m0a7aFg7a0a.k0c7bFa7dFa7a0a.j0aCb4a0a7cFb7cCa0a.h0a4a0bCa4a7c4b7c0aCa0a.f0a7aFb7aCb"
      "0a7f0aCc0b.d0a7b0a7aCa4b7fCa4aCd0a.d0d4c0a7d0a4b0dCa0a.d0a4c0b8a7d8a0a4a7aFb7a0b.e0c.a0a4a8a7c4a0bFa0a7aFa7a0a.i0a4b0a7bCa0a4a0f.i0a4c7a0aCa4a0a4d0a.j"
      "0a4a0a7a0a4aCb4a0d.j0a4fCc0a.m0a4dCa4bCc0a.l0a4cCa4dCb4a0a.k0a4cCa0a4aCa4aCc0a.j0a4dCa0a4bCa4bCa0a.j0a4e7a0a4aCa4bCa0a.k0bFc8a4bCa4bCa4a0a.k0a6d0a4f0a"
      ".q0a7aFb6aFa0a.q0a6e0a.c" },
    { 32, 22, 0, 1,
      ".m0e.z0aFe0a.x0aFg0a.v0aFb0bFa0bFb0a.u0aFa0aFb0aFb0aFa0a.t0a7a0aFa0a8aFa0a8aFa0b.b0a.a0b.i0a.a0a.b0a7a0aFa0bFa0bFa0a7a0bFa0aFb0a.g0aFa0aFa0c7cFb7aFb7c"
      "0aCaFb7aFb0a.e0aFd0aCa0a7d0c7cCcFa7cFa0a.e0aFc7a0aCa4a0a7c8c7cCa4aCaFb7aFa0a.g0aFa7a8a0aCc4a7g4bCa4a7b0b.h0d4cCa0a7f4a0a4c0a4a0a.i0a4h8a7e8a4c0a4b0a.j"
      "0b4c0a4a8a4a7d4a0d.a0b.b0a.i0d4aCa4a0a7c8a4bCb0b.c0aFa0a.g0aFa0a4bCc4a7c4bCe0cFa6aFa0a.e0a7bFa4bCc4a7b0a4dCd4a6a7a6b0a.e0a8a6c4bCa4b7b4d0a4bCa4bFa6b0a"
      ".g0a8b6aFa4b0a4a7a4d0a4a0a4c6a7a6b0a.h0a8a6bFa0a4b8a4a0b4d0a4b6a8a6a0a.j0a8b0f.b0g7a6b0a.k0c.n0c.e" },
    { 24, 25, 0, 7,
      ".g0e.r0aFe0a.p0aFg0a.n0aFb0bFa0bFb0a.m0aFa0aFb0aFb0aFa0a.l0a7a0aFa0a8aFa0a8aFa0b.l0a7a0aFa0bFa0bFa0a7a0a.k0a7cFa7cFa7c0a.k0a8a7d0a7dCa0a.j0a4a0a7h0a4a"
      "0a.j0a4b0a7f0a4aCb0a.i0a4c8a7e0a4aCb0a.i0a4aCa4b8a7c8a4cCa0a.i0a4aCa4a0b8b0b4aCa4aCa0a.i0a4bCa4b0b4aCa4aCb0a.j0b4aCb0aFa7b0a4aCb0a.k0a4bCa0a8a7a8a0aCa"
      "4a0a.l0b4aCa0c4aCb0a.m0a4a0b4b0d4a0a.k0a4cCc4bCc0a.j0a4bCa4aCb4a0a4bCb4a0a.i0a4aCb4aCa4b0a4cCb4a0a.h0a7a4d0a4b0a4dFa0a.h0a6bFa0b6a.c0a4bFa6a0a.i0a6aFb"
      "7a0a.b0a7aFa6b0a.h" },
    { 32, 30, -8, 2,
      ".p0g.x0aFg0a.v0aFi0a.u0aFi0a.u0aFa7bFa7e0a.u0aFd7e0a.u0a7cFa7aFa7c0a.t0a7aFa7e8a7b0a.n0a.e0a7g0d.i0a.a0c7a0a.d0a7f0a4c0b.f0bFa0aEb7c0f7d0a4bCc4a0a.e4b"
      "7a0a7a0bFc8aCc0a7d4bCf0a.f0a.a0c8aFb7a0aCb4a8a7b0a4aCb4aCb4a7b0a.j0a7c0aCa4b0a7b4hFb7a0a.j0d4d7b8b4c8a0a7aFb7a0a.j0a4a0b4c0a7b0a4a8a4cCa0aFb0a.l0a4c0c"
      "7a0b8a4cCa4b0b.n0c.b0a7a.b0a4cCa4aCa0a.u0a.a0a4cCa4aCb0a.w0a4aCe4a0a.v0a4bCb4aCa4b0a.u0a4bCc4bCa0b.u0a4bCb4b0aCa0aCa0b.s0a4bCa4aCa0a4bCd0b.q0a4bCa4aCa"
      "0a4dCb4a6a0a.p0a4bCa4b0c4aCa4c6a0a.p0a4cCa4aCa0a.a0a4bCb6a0a.n0a7a4g0b8a7aFa4a6a0a.n0a7aFb4e0a.a0a6d0b.n0a6h0a.i" },
    { 32, 31, -8, 0,
      ".p0g.x0aFg0a.v0aFi0a.u0aFi0a.u0aFa7bFa7e0a.u0aFd7e0a.u0a7cFa7aFa7c0a.n0a.e0a7aFa7e8a7b0a.i0a.a0c7a0a.d0a7g0d.g0bFa0aEb7c0e7f0a4c0a.g4b7a0a7a0bFc8aCc0a"
      "7d4cCc0c.f0a.a0c8aFb7a0aCc7c0a4bCg0b.i0a7c0aCa4b7c4dCa4bCa4bCb0a.i0d4c7c8b4aCa4eCaFc0a.h0a4a0b4c8a7b0a4e0a4b0a7aFb0a.i0a4c0c7a0b8a4cCa0b4a0cFa0a.j0c.b"
      "0a7a0c4dCa0a4c0b.p0b4b8a4bCa8aCa0e.q0a4bCa4cCc0a.u0a4aCa4aCa4bCa4aCa0a.t0a4aCc4cCd0a.s0a4aCa4c0a4aCa4aCb0a.s0a4cCa4cCa4aCc0a.s0a4cCa4a0a4bCa4aCa4a0a.r"
      "0a4cCa4a0a4bCa4bCa7a0a.r0a4c6a4a.a4aCb4bFa0a.s0a4b6a0a.a4bCb4a6a0a.s0a7b6a0a.b4bCa4a6a0a.t0c.c0a4c6a0a.z0a7aFa6b0a.z.a0d.c" },
    { 32, 29, 0, 2,
      ".m0e.z0aFe0a.x0aFg0a.w0aFg0a.v0a7aFg0a.v0a7aFa7bFa7bFa7a0a.u0a7aFg7a0a.u0a7i0g.p0a7cFb7b0a4aCeFa0a.o0a7g4aCb4b0a7bFa0a.m0a4a7f0a4d0eFa0a.k0a4b0a7e4c0b"
      ".e0a.l0a4bCa8a7d4b0a.t0a4bCb0a7c4b0a.t0a4bCb4a7c0a4a0a.u0a4aCb4b7c4aCa0a.t0a4bCa0aCa0a7cCb0a.s0a4b0cCa0a8a7bCa0a.t0a4aFb0a4dCc0a.s0a4a0aFb0b4cCb0a.r0a"
      "4a0b7b8a4dCa4aCa0a.p0a4b0a7cFa0a4a0a4cCa0a.p0a4b0a7bEaFa0a4a0a4cCa0a.p0a4b0a7a0b7a0c4d0a.p0a4c0aFb0a.b0b7bFa0a.o0a7a4b0aFa0a4aFa0a.b0a6c0a.o0a6aFa7aFa"
      "0b4a0a.d0c.q0a6c0c.z0c.s" },
    { 24, 40, 0, -8,
      ".j4a0a.v4a0a.u0a7aFa0a.u0b.u0a7b0a.t0a7b0a.s0aFb7a0a.r0bFc0a.q0a4bFb0f.m0a4b7aFaCaFe0a.l0a4b0bCa7aFa7bFb0a.k0b4dFe7a0a.k0a4a0bCb0aFd7b0a.j0a4bCb0b7cFa"
      "7b0a.j0a4bCb0a7aFb7c0a.k0a4bCb0a7e0b.k0a4cCa0a7eCa0a.l0a4bCa0a7eCb0a.k0a4bCb0a7dCc0a.j0a4bCc7c0aCa4aCb0a.j0a4aCc8a7b4cCb0a.j0a4bCb0a7b4a0a4aCc0a.j0a4a"
      "Cc7a0a4a0b4a0bCa0a.i0a4bCb7a4b0a4a8a7aFa0b.i0a4bCb0a4b0a4a7aFc0a.h0a4aCe8a4a0a4a0bFb0a.h0a4aCc4aCc0b4a0a7aFa0a.h0a4aCa4aCa4bCc0e.h0a4bCa4b0a4aCa4aCb0a"
      ".k0a4bCa4c0a4bCb0a.k0a4bCa4d0a4aCc0a.j0a4aCb4a0a4dCa4aCa0a.j0a4aCb4c0a4dCa0a.j0a4bCa0a4a0a.a0a6a4d0a.i0a4bCa0b.c0a6a4a7aFa0a.h0a4aCa4b7a0a.d0a6c0a.h0a"
      "4aCa4bFa0a.e0c.i0a4cFa6a.s0a7a6b0a.t0c.m" },
    { 24, 40, 0, -8,
      ".k4a0a.v4a0a.u0a7aFa0a.t0c.u0a7b0a.r0c7b0b.p0a4a0a7aFb7a4a0a.n0a4aCa0aFd0aCa0a.m0a4aCaFb8a4a0bCa0a.l0a4a0a4aCb0a4cCb0a.k0a4aCa4aCbFb0bCc0a.j0a4aCb0a7b"
      "Fa7a4aCc0b.h0a4bCb0aFd4bCc0a.h0a4bCb0a7aFc0a4bCb0a.h0a4bCb0a7e0a4aCb0a.h0a4bCb0a7bFb7b0aCb0a.i4cCa0a7e0a4aCb0a.i0a4bCb7e4bCa0a.j0a4bCb7e4bCa0a.j0a8a4a"
      "Cb8a7d4aCa0a.l0a4aCb0a7c8aCb0a.l0a4bCa0a7c0aCa4a0a.l0a4cCa0a7b4aCa0a.n0a4aCb0a7b4aCa0a.n0a8a4aCa0a7a0aCa4a0a.n0a4aCa4aCa0aCb4a0a.n0a4cCd4a0a.n0a4aCf4a"
      "0a.n0a4aCg0a.m0a4bCc4aCc4a0a.l0a4aCh4a0a.l0a4aCd4aCd4a0a.k0a4aCa4aCb4aCd4a0a.j0a4bCa4aCb4bCc4a0a.j0a4aCb4aCa4a0a4aCa4aCb0a.j0a4bCa4aCa4a0a4aCa4aCb4a0a"
      ".i0a4aCb4c0a4dCa4a0a.h0a4d0a4a0b4b0a4c0a.h0a7aFa6aFb0a.a0c7a6aFc0a.g0a6e0a.b0a6f0a.c" },
    { 32, 30, 0, 2,
      ".i0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7eFa7bFa0a.u0a7eFd0a.u0a7cFa7aFa7c0a.u0a7b8a7eFa7a0a.e0a.n0d7g0a.d0a7a0c.i0b4d0b7e0e7cEb0aFa0b.d0a4fCj8aFc0b7a0a7a4b.c"
      "0a4fCc4dCc0a7aFb8a0a.a0a.a0a.e0a4fCa4c8a4dCa0a7c0b.i0a4eCa4b8aCa4f0e.j0a4b0a4g0b4d0b4a0a.l0c4dCb0a7b0b4d0a.o0a4eCa0b7a0a.a0d.p0a4cCb0a.b0a.u0a4dCc0a.w"
      "0a4eCc0a.v0a4fCb0a.v0a4dCa4aCc0a.s0b4c0a4bCa4aCb0a.q0b4f0a4aCa4aCb0a.p0a6a4g0a4aCa4aCb0a.p0a6a4f0a4a0aCa4aCb0a.p0a6a4d0b4a0a4cCb0b.p0a6a4a7b.a0b4cCcFb"
      "0a.p0a6d.a0a4bCbFe0a.p0d.a4aCb6g0a.m" },
    { 32, 31, 0, 0,
      ".i0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7eFa7bFa0a.u0a7eFd0a.u0a7cFa7aFa7c0a.u0a7b8a7eFa7a0a.e0a.n0d7g0a.d0a7a0c.a0a.g0b4d0b7e0e7cEb0aFa0b.d0a4fCj8aFc0b7a0a7a"
      "4b.c0a4fCc4dCc0a7aFb8a0c.a0a.e0a4fCa4c8aCc4aCa0a7c0a.j0a4b0a4bCa4b8aCa4f0d.l0c4g0b4d0b4a0a.n0a4d0c7b0b4d0a.o0a4eCa0b7a0a.a0d.p0a4cCe0b.u0a4aCa4aCf0a.u"
      "0a4aCa4aCb4aCc0a.t0a4bCc4bCd0a.s0a4aCd4a0aCa4aCb0a.r0a4aCb4aCa4a0a4aCa4aCb0a.q0a4bCb4aCa4bCa4c0a.r0a4aCa4aCa4b0a4aCa4aCb0a.q0a6a4cCa4cCb4aCa0a.r0a6a4c"
      "Ca0a4a0a6a4b0a.s0a6a4c0a.a0c6a7a0a.s0a6a4c0a.d0b.u0a6aFa7a0a.z.b0c.y" },
    { 24, 31, 0, 0,
      ".h0g.c0a.l0aFg0a.a0aFa0a.j0aFi0bFa0a.j0aFi0bFa0a.j0a7eFa7bFa0a.a0a.k0a7eFd0a.m0a7cFa7aFa7c0a.m0a7a8aFa7eFa7a.n0c7g.a0a.k0a4c0c7c0bFa0a.j0a4bCc4a0cFc0a"
      ".i0a4cCd4a0aCbFb0a.i0a4dCg7a8a0a.i0a4fCf0b.i0a4d0a4g0a.j0a4cCb0d4c0a.j0a4cCd0a.a0c.k0a4cCc0a.p0a4cCa4aCa0a.q0a4dCb0a.p0b4cCc0a.o0a4a0a4bCd0a.o0a4a0a4a"
      "Cd0a.n0a4a0a4a0aCa4aCb0a.n0a4a0b4aCa4aCa0a.o0c4aCa4aCb0a.o0b4dCa0a.p0b6a4cCa0a.q0b6a4a7aFb0a.r0a6d0a.s0d.j" },
    { 24, 27, 0, 0,
      ".p0c.m0g.aFc0a.k0aFg0a.aFb0a.j0aFi0aFb0b.i0aFi0a.a7aCb0a.h0a7eFa7bFa0a.a0a4aCa0a.h0a7eFd0a.aFa0aCa0a.h0a7cFa7aFa7b4aCa0aFa0b.i0a7a8aFa7c0aCd0b.k0c7b0a"
      "Ce4a0a.j0a4c0aCc4aCa4b0a.k0a4cCc4aCa4a0b.l0a4dCa4c0a.n0a4f0b.o0a4cCa4a8a0a.p0a4cCa4a0d.n0a4bCg0a.m0a4dCf0a.l0b4gCb0a.l0a4a0a4b0b4aCc0a.m0a4a0c4aCc0a.o"
      "0b4aCa4aCa4a0a.p0a4cCa4a0a.q0a6a4e0a.q0a6a4bFb0a.r0a6d0a.s0d.i" },
    { 24, 31, 0, 0,
      ".z.f0g.p0aFg0a.n0aFi0a.m0aFi0c.k0a7eFa7bFa0aFb0a.j0a7eFd0aFb0a.j0a7cFa7aFa7c0aFb0a.j0a7a8aFa7eFa0a8a7a0a.k0c7f0a8a0b.k0a4b0c7c0bFa0a.j0a4bCc4a0a4aCb4a"
      "Fa0b.i0a4dCf4a0a4a0a.i0a4cCb4bCd4b0a.i0a4aCc4a0a4f0a.j0a4cCa4a8a0f.k0a4cCc0a7a0a.n0a8a4cCb4a0a.p0a4aCe4a0a.o0a4dCc0a.p0a4eCb0a.p0b4dCa0a.o0a4dCa4aCa0a"
      ".p0a4a0a4bCb0a.p0a4a0b4aCa4a0a.q0a4cCa0a.r0a4bCb0a.r0a6a4c8a0a.r0a6a4bFb0a.r0a6d0a.s0d.g" },
    { 24, 27, 0, 0,
      ".i0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0a.m0a7eFd0a.m0a7cFa7aFa7c0a.m0a7a8aFa7eFa7a0b.k0b7i0aFa0a.k0g7c0aFa0a.k0a8a4bCg0b.k0a4aCc4cCd0a.k0a4fCb4c0a.k"
      "0a4b8e4a0c.m0a4f0a.p0a4dCa8b0b.o0a4bCf0a.n0a4eCd0b.m0a4b0a4bCc4aCa0a.m0b4bCa4b0a4aCa0a.n0a4c0b4bCa0a.m0a6c7a6a4bCa0b.m0a6e4b0aFa0a.m0a6e7a4a0aFa0a.n0a"
      "6dFa0a.a0a.p0b6bFa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".i0d.r0bFd.q0aFf.p0aFe7b.p0a7aFa7bFc.p0a7aFf.p0a7cFa7c.q0a7dFb.q0a7a0b7c0a.q0a7aFa0bCb0f.k0a7aFb0a4aCeFa7a0a.j0a7aFa7a0a4dCc0b.k0c4cCf0a.j0a4a0a4iCa0a"
      ".k0b4c0d4c0a.l0d.d0c.l0a4aCc0a.c0c.l0a4aCd0cCc0a.k0a4aCc4b0aCe0a.k0c8a4a0aCe4a0a.k0aFa4dCb4c0a.l0a6b4e0a4bFa0a.k0a6b7a6aFa4a0a4a7aFa6a0a.l0a6cFa0b4aFa"
      "6b0a.m0a6bFa0a.a0a7a6a0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.tFd0a.sFe0a.rFf0a.q7bFd0b.p7dFb7a0a.p7g0a.p7g0a.j0a.e8a7f0a.i0aFa0a.d0b8a7c0a.j0aFa0k.l0a4dCe4a0a.k0a4bCi0a.k0a8a4gCc0a.l0a4c8cCd0a.m0b8b4cCb0a.m"
      "0a4cCf0a.l0a4aCi0a.l0a4bCa4f0a.l0a4d0f.m0a4b0b4a0c.o0a4a0a4c6aFa6a0a.m0a7a0b4a6aFa6c0a.m0a6a0b7a6e0a.n0cFa6d0a.r0aFa6a0b.t0b.p" },
    { 24, 27, 0, 0,
      ".o0e.r0aFe0a.p0aFg0a.n0a7aFh0a.m0a7bFg0a.l0a7eFd7a0a.l0a7i0a.m0a7i0a.m0b7g0a.j0a7aFa0a4b0b7c0b.k0a7a4bCb4b0cCa4a0a.j0a7a4aCj0a.k0a4aCa4aCh0a.j0a7a4cCe"
      "4aCa4a0a.k0a7a8aCf4b8a0a.l0a4aCf4b0a.l0a4aCa4aCe4aCa0b.k0a4cCb4aCe4a0a.j0a4dCa4cCa4aCb0a.k0b4e0a4d0a.l0b4f0a4a0a.l0a4c0a4a8b4b0aCa0a.j0a4f0a8b4c0a.i0a"
      "6a7a4c8a0a.a0c7a6a0a.j0a6a7a4a0b.d0a6a0a.l0a6a0a.f0b.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.c0g.l0aFa0a.a0aFg0a.k0aFa0bFi0a.j0aFa0bFi0a.j0b.a0aFa7bFa7e0a.m0aFd7e0a.m0a7cFa7aFa7c0a.l0a7aFa7e8a7b0a.k0b7i0a.k0aFa0b7c0f.k0aFb4a0c4aCd0a.k0aFb"
      "0aCb4cCd0a.j0a7b0a4aCh0a.j0c4gCc0a.j0a4c0c8b4bCc0a.j0c7b0a4cCd0a.m0a7b4dCc0a.n0a7a0a4aCa4aCc0a.o0a4bCd4a0a.o0b4bCc4a0a.n0a4aCe4a0a.n0a4aCd4c0a.n0a4aCb"
      "4b0a4a0a.o0a4bCb4b0a4a0a.o0a4aCa4aCa4a0a4a0a.p0a4cCa0a6a0a.o0a8a0a4cFa0a.o0a4b8a4bFa6a0a.o0a4dFa6a0a.q0a7a6c0a.s0d.k" },
    { 24, 28, 8, 0,
      ".d0c.a0g.l0aFc0aFg0a.k0aFb0aCaFh0a.i0a4aFa7a0aCaFh0a.i0a4a0bCb7bFa7e0a.i0a4cCb0aFb7e0a.j0a4bCb0a7aFa7aFa7c0a.j0a4cCb0a7c8a7b0a.k0a4cCb0a7d0a.m0a4cCa4a"
      "0dCa0a.m0a4bCc4bCb0a.n0a4cCf0a.n0a4dCd0a.o0a4bCa4aCc0a.o0a8a4bCa4aCb0a.p0a8a4bCc0a.n0c4cCc0a.m0a4cCb4bCb0a.l0a4cCb4aCd0a.l0a4bCb4aCa4aCb4a0a.l0a4cCa4a"
      "0a4d0a.m0a4cCa4a0b4a0a.o0a4bCb4aCa0a.q0a4bCb4a0a.p0a4e6a0a.p0a7a4b6b0a.q0a6c0b.s0c.l" },
    { 24, 31, 8, 0,
      ".z.f0g.p0aFg0a.n0aFi0a.k0cFi0a.j0aFb0aFa7bFa7e0a.j0aFb0aFd7e0a.i0a7aFb0a7cFa7aFa7c0a.h0a4a0c7aFa7e8a7b0a.h0a4d0a7f0c.j0a4bCb0a7b0c4aCb0a.i0a4cCb0b4bCd"
      "0a.j0a4cCi0a.k0a4dCg0a.l0b4fCc0a.m0d8c4aCb0a.l0a7b0a8a4bCd0a.l0a7a0b4dCc0a.m0b4cCc4a0a.n0a4bCe4a0a.n0a4bCc4a0b.n0a4bCc4a0a.p0a4bCb4a0a.q0a4bCc0a.q0a4b"
      "Ca4aCa0a.r0a4cCa0a.r0a4cCa6a0a.p0a4e6a0a.p0a7a4b6b0a.q0a6c0b.s0c.o" },
    { 24, 37, 8, -7,
      ".i4a0a.v4a0a.u0aFb0a.u0b.u0a7b0a.t0a7aEa0a.t0a7aEa0a.s0aFb0b.r0aFb0f.o0aFa7a0a7aFd0a.o0bFg0a.n0aFa7aFg0a.m7aFa7aFg0a.l0a7aFi0a.l0a7bFh0a.l7eFf0a.i0b.a"
      "7fFd7a0a.h0aFb0b7a0a7h0a.h0aFa7a0a4a0b4a7f0a.h0a4a0b4bCc0f.i0a4b8a4aCb4aCf0a.j0a4fCd4a0a.l0e4bCc4a0a.o0a4cCc0a.o0a4bCa4aCb0a.o0a4bCd4a.p0a4aCc4b0a.o0a"
      "4bCb4b0b.o0a4aCb0cCa0a.o0a4bCb4a0a4a0a.p0a4cCa4a0aCa0a.p0a4aCd0b.q0a4bCb4a0a.p0a4e6a0a.p0a7a4bFa6a0a.q0a6c0b.s0c.o" },
    { 24, 37, 0, -7,
      ".l0a4a.v0a4a.u0aFb0a.u0b.u0a7b0a.t0aEa8a0a.s0bEa8a0a.q0bFbEaFa0a.p0aFc0aEaFb0a.n0aFd0bFc0a.l0aFd0a4a7aFb0b.l0aFc7a0a4a0aFa0aFa7a0a.k0a7d0a4b0bCa0a.l0a"
      "7c8a0a4c0aCa7a0a.l0a7b0a4bCc4a7a0a.m0a7a0a4aCb0a7c0a.a0a.l0a4bCa0a7d0bFa0a.k0a4aCb0a4a7c0bFa0a.k0a4aCb4aCa7c0bFa0a.k0a4bCa4aCa7b0a.b0a.l0a4bCc7b0a.o0a"
      "4bCa4aCa7b0a.o0a4dCa7a0a.q0a4cCa4a0a.q0a4cCc0a.p0a4dCc0a.p0a4dCb0a.q0b4bCc0a.p0a4a0a4aCa4aCa0a.p0a4a0a4cCa0a.o0a4a0b4bCa4a0a.o0d4c0a.q0a6a4d0a.q0a6a4d"
      "0a.r0a6a4cFa0a.r0a6c7a0a.s0d.f" },
    { 24, 32, 0, 3,
      ".z.e0f.f0a.j0aFf0a.d0aFa0a.h0aFh0a.c0aFa0a.g0a7aFi0a.b0aFa0a.g0a7bFg7a0a.c0a.h0a7cFf7a0a.l0a7cFa7bFb7b0a.l0a7cFb7cFa7a0a.m0a7eFb7b0a.n0a7g0aCa.n0c8a7d"
      "0aCa.m0a4aCc7eCa.l0a4bCa4bCa8a7c0a.l0a4bCa4a0a4aCa0a7c0a.k0a4bCa4a0a4c8a7bCa0a.j0a4bCa4a0b4c0a7aCb0a.i0a4cCa0c4c7aCb0a.i0a4bCb0a.a0b4bCa4aCb0a.h0a4cCb"
      "0a.b0a4cCb0a.i0a4e0a.b0a4aCb4a0a.i0a4b0d.a0a4bCb0a.j0a4a0aFb0c4bCb4a0a.j0bFa7bFa0aFa4cCa0a.l0aFa7b0b6a4bCc0a.l0a7b0a.a0a6b4c7a0a.k0a7b0a.b0b6aFb7a0a.k"
      "0a7b0a.d0a6b0a.m0b.f0b.m0aFb0a.u0a4a.v0a4a.n" },
    { 24, 30, 8, 4,
      ".d0a.v0aFa0a.h0c.j0aFb0a.d0cFc0a.i0aFb0a.c0aFg0a.h0bFaCa0a.a0aFh0a.g0a4a0a4bCa0aFg7c0a.f0a4cCb0bFd7e0a.g0a4cCb0a7aFb7f0a.h0b4bCb0aFb7f0a.j0a4cCa0aFa7e"
      "0a.l0a4aCc4a7d0a.n0a4cCb4b7a0a.n0a4aCg0a.n0a4bCc8a4aCa0a.m0b4aCc8b4aCa0a.k0b4bCb8d4b0a.j0a4bCc4c0a4b0a.j0a4cCb4c0a4bCa0a.j0a4bCb4a0d4bCb0a.j0a4aCb0d4d"
      "Ca0a.j0a4bCc0b4b0c.l0a4aCa4aCb0b7c0a.m0a4bCa4a.a0a7aFa7a0a.l0a4e6a0a8a0b.l0a7a4c6b0aEa8a0a.m0a7aFa6b0cEa7a0a.n0a6b0a.c0b.p0b.c0aFb0a.u4a0a.v4a0a.j" },
    { 32, 29, -8, 1,
      ".t0a.z.d0aFa.f0a.v0aFb.fFa0a.u0aFb.fFa0a.u0aFa7a.f7a0a.u0aFb.f7a0a.u0a7b.f7a0a.n0a.e0a7aFa7a.f7a0a.i0a.a0c7a0a.d0a7c.f0a.h0bFa0aEb7c0e7c0a4bCb0c.g4b7a"
      "0a7a0bFa7b4bCb7c0a4eCb0a.h0a.a0c8aFb7a4bCa7c0b4cCd0a.l0aFc0a4b0a7b.b0a4eCa0a.m0d4c7b.c0b4bCb0a.n0a4d0a8a7a.d0a4aCd0a.n0f7a.c0a4dCb0a.s0a7a.b0a4bCe0a.t"
      "0a.a0a4dCd0a.v0a4bCd4a0a.v0a4bCb4b0b.w0a4bCb4a0a.y0a4bCb0b.z0a4bCb4a0a.y0b4aCa4aCa4a0a.z0a4aCa4aCa4a0a.y0a4d6a0a.x0a7a4c6a0a.y0a6d0a.z.a0d.d" },
    { 32, 31, 0, 0,
      ".z.p0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7eFa7bFa0a.u0a7eFd0a.u0a7cFa7aFa7c0a.u0a7a8aFa7eFa7a0a.e0a.n0d7g0a.d0a7a0c.a0a.h0a4d0l7cEb0aFa0a.f0a4cCl8aFc0b7a0a7a"
      "4a.f0a4bCe4dCc4a7aFb8a0c.a0a.f0a4cCb8a4dCe4a7c0a.k0a4f8b4eCb4a0c.l0a4g0d4g0a.l0a4dCa4a0a.a0a7b0c4c0a.m0a4dCa4a0a.a0a7a0a.c0c.o0a4dCa4a0b7a0a.u0a8a4bCa"
      "4aCa0a.a0a.v4a0a8a4bCc0a.w0c8a0a4aCb0a.w0a4a0b4aCc0a.v0a4a0a4bCd0a.v0b4bCa4aCa4a0a.w0a4dCa4a0a.x0a6a4bCa8a0a.z0a6a4d0a.z0a6b4b0a.z.a0b6aFa0a.z.c0b.t" },
    { 24, 32, 0, 0,
      ".j0f.q0aFf0a.o0aFh0a.n0aFi0a.m0a7aFg7a0a.m0a7i0a.m0a7i0a.m0a7i0a.m0a7i0a.m0b7g0a.o0i.o0a4cCb4aCa4a0a.m0a4bCh0a.l0a4cCd4aCb4a0a.k0a4a8a4aCd8aCc0a.k0a4a"
      "Ca4aCd8a4aCb0a.l0b4aCd4bCb0a.m0a4aCd0a4aCb0a.m0a4aCd0a4bCa0a.m0a4aCe0a4aCa0a.l0a4aCf0a7b0a.l0a4aCf0c.m0a4aCa4aCa4aCc0a.n0a4aCa4aCa4aCc0a.n0a4aCa4aCa0a"
      "4aCa4a0a.n0a4cCa0a4aCa4a0a.o0a4bCb7aFb0a.o0a4bCb6c0a.o0a4d0a.q0a4a7aFc0a.q0a7aFa6d0a.p0a6b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0aFf0a.o0aFh0a.m0a7aFh0a.m0a8aFg7a0a.m0a7i0a.m0a8a7h0a.m0a8a7h0a.m0a8a7a8a7f0a.n0a8a7a8a7a8a7a8a0b.n0i.o0a4bCa4aCc0a.o0aCa4bCa4aCa4b0a.m0a4aCa4c"
      "Cb4b0a.m0a4b8a4cCa4a8a0a.l0a8aCa4a0a4e0b.l0a4c0a4cCa4a0b.l0a4b8a0a4aCa4c0c.k0aFa4a0a4bCa4aCa4a0a4a0a.k0a7b0a4aCa4aCc4aCa0a.l0c4bCd4aFa0a.m0a4dCa4aCb0b"
      ".m0a4dCa4aCb0a.n0a4fCb0a.n0a4c0a4bCa4a0a.n0a4c0a4bCa4a0a.n0a4eCb0a.o0a6c4aCa4aCa0a.r0a4d0a.r0aFc6a4a0a.p0a6dFb0a.q0d6b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0aFf0a.o0aFh0a.n0aFi0a.m0a8aFg7a0a.m0a8a7a8a7a8a7d0a.m0a8b7g0a.m0a8a7a8a7f0a.m0a8b7a8a7a8a7c0a.m0b8g0b.n0i.o0a8a4e8a0a.n0a8a4a8a4e0a.n0a4a8a4a8a"
      "4e0a.m0a8a4a8a4c8a4b0a.m0b8a4a8a4b0a8a4b0a.l0b8b4a8a4a0a4a8a4a0a.m0a8a4a8a4a8a0a8a4b0a.m0a4bCa4c0a4a7a0a.l0a4bCa4aCa4b0a7b0a.l0a4aCa4aCc4a0c.m0a4bCc4b"
      "0a.o0a4aCc4b0a4a0a.n0a4bCa4b0a4a0b.n0a4cCa0a4a0a4a0a.n0a4d0b4a0b.o0a4aCa4e0a.o0a4bCa4a6c0a.o0a4d0a.q0a4a8a7c0a.q0a7b6d0a.p0a6b0d.h" },
    { 24, 32, 0, 0,
      ".l0f.q0a7bFa7aFa7a0a.o0a7bFa7aFd0a.m0a8a7aFa7aFd7a0a.m0a8a7bFa7aFb7a8a0a.m0a8d7a8c7a0a.m0a8a7a8a7a8a7a8a7a8a0a.m0a8d7a8a7a8a7a0a.m0a8c7a8a7a8a7a8a0a.m"
      "0b8g0b.n0i.n0a8a4a8a4a8a4a8a0a.o0a4a8a4a8a4a8c0a.m0a4a8a4a8a4a8a4a8b0a.m0a8a4a8a4a8a4a8c0a.l0a8a4a8a0a8a4a8c0b.l0a4a8a4a0a4a8d0b.l0a8a4a8a0a8e0c.k0a7b"
      "0b8a0a8a0a4a0a7a0a.k0a7b0c8a0a4a0b7a0a.k0e4a0a4a0a4a0c.l0c8a0a8a0a4a0a4a0a.n0a8a0a4a0a4a0a4b0a.n0f4c0a.n0a8a0a4a0a4a0a4b0a.n0f4c0a.n0a4a0a4e0a.o0a8b4d"
      "0b.r0b4a0a4a0a.r0a4a0a4c0a.p0a8d4b0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0a8a7a8a7aFa7a0a.o0a8a7a8a7aFa7aFa7a0a.n0a8b7aFa7aFa7aFa7a0a.m0b8b7a8a7aFa7b0a.m0b8a0a8f0a.m0a8a0a8b7a8a7a8a7a0a.m0b8a0a8b7a8c0a.m0a8a0a8d7a8a7a"
      "0a.m0b8a0a8a0a8c0b.m0j.o0b8f.p0a8a0a8e0a.n0a8a0a8a0a8e.n0b8a0a8a0a8d0a.m0c8a0a8b0a8c.m0b8a0a8a0a8a0a8b4a0a.m0b8a0a8b0a8a4a8a0a.m0a4a0f8a7a0a.m0b4a0a4a"
      "0c7a8a0a.l0b4a0a4a0g.l0a4a0i.m0b4a0a4a0e.n0c4a0f.n0b4a0a4a0a4a0c.n0a4a0h.o0a4a0a4b0d.o0b4a0a4a0d.o0c4a0b.q0c4a0a4a0a.q0b4a0a6a0a6a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFb0a.m8aFb0a.j0cFb0a.jFb0f.h8aFb0aFd0a.g0aFb0aFe0a.f0a7aFa0aFf0a.e0a7aFa0aFf0a.e0a7aFa0a7aFd7a0a.e0a7aFa0a7f0a.e0a7aFa0aFa7e0a.e0a7aFa0a7e0a.f0a"
      "7aFa0a7d0a.g0a8aCb0d.g0a4dCa4aCb0a.f0a4fCb0a.g0b4dCb0a.g0a4dCc0a.h0c4aCc0a.i0a4bCc0a.i0a4bCc0a.i0a4bCc0a.i0a4bCd0a.h0a4cCa4aCa0a.h0a4cCa0a4a0b.g0a4cCa"
      "4aCa4a6a0a.f0a4cCa0a4b6a0a.f0a4cCa0a4b6a0a.g0a4bCb4a6a0a.h0a4cCa4a0a.j0a4bCc0a.j0a4bCb4a0a.i0a4d0a.i0a4c6a4a0a.h0a7aFa4a6a0b.j0a6b0a.d" },
    { 16, 37, 0, 0,
      ".l0c.l0aFc0a.k0aFb0a.l0b8a0a.f0fFb0a.f0aFd0aFc0a.e0aFe0aFa0b.e0aFf0a8a0a.f0aFe7a0a8a0a.f0aFf0a8a7a0a.e0a7aFc7b0a7b0a.e0a7eFa0a7b0a.f0a7d0a4a7b0a.g0a7c"
      "0a4aCb4a0a.f0e4d0a.f0a8a4a8b4bCa0a.g0a8a4a8b4c0a.g0a8a4f0a.g0a8a4b8c4a0a.h0a8a4b0c.i0b4d0a.i0a8a4d0a.i0a4e0a.g0c4e0a.e0b4a8a0a4e0a.d0a6aFa4i0a.c0a6aFa"
      "4c0a4e0a.c0a6a4c8a0a4cCa4a0a.c0a6a4b8b0a4cCa0a.e0a4a8a0b8a4bCa4a0a.e0a8a0a8a4dCa0a.g0b4dCa4a0a.h0a6aCa4bCa0a.i0a6aCd0a.j0a6aCbFb0a.j0a6aFa7aFa0a.k0a6b"
      "0a.f" },
    { 24, 18, 0, 0,
      ".a0k.l0a7aFd0aFd7a0a.k0aFc7a0aFf7a0a.k0bFa0cFe7b0b.mFb0aFd7b0a4a0a.l8aFe7c0aCa0a.l0aFb7f0aCa0a.l0a4aCa0aFa7d0a4a6a0a.k0a4aCb0a7c0aCa4a6a0a.l0a4aCa0d4a"
      "Ca6b0a.l0a4aCb4aCd0f.i0a4bCf0b4a7a6a8a0a.i0a4aCa0a4aCa4aCc4aFa6b0a.j0b4cCa4aCb4b7a6a0a.k0a4dCa4eFa0a.l0a4f0d.n0a4c0b.s0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0aCh4aFa6a0a.k0d4dCa4aFa6b0a.i0a7d0aCa0aCa4b7a6b0a.h0a7aFc7b0aCa0b4b7a6a0a.h0aFe7b0aCa0e.h0aFg7b0b.l0aFg7b0aCa0a.j0b7aFe7c0aCa0b.h0aFa0bFd7c0a4a"
      "Ca4aFa0a.g0aFb0b7aFb7aFa7a0a4bCb6a0a.g0bFa0b7c8a0aCa4aCa4b6a0a.i0a.a0eCb4bCb6a0a.k8aFc4c0a4c6a0a.k0b7c4b.a0a7a6a0a.n0d.c0b.h" },
    { 24, 21, 0, 3,
      ".n0e.r0a7e0a.p0a7aFd7b0a.n0a7aFf7b0a.m0aFa7aFf7a0a.k0b8aFh7a0a.g0dCa0a7cFa7aFd7a0a.f0aCb8aCa4a7bFa7bFa7aFa7c0a.e0a4a0a8a0a4b8a7bFa7aFb7c0a.f0b7aFa0a4a"
      "0a7h0c.g0aFc0b7d8a4aCc4a0a.g0aFb0a.a0a7b4a8a4a8a4aCc0a.g0c.a0a8a7a4b0a8a4a0a4aCb0a.k0a7a0a4c0c4aCb0a.l0a.a0c.b0a4aCb0b.r0a4aCc0a.q0a4bCc0a.q0bFb0aCa0a"
      ".q0aFc0b.s0aFb0b.t0c.d" },
    { 16, 27, 0, 5,
      ".e0e.j0aFe0a.h0aFg0a.g0aFg0a.f0a7aFa7bFa7bFa0a.f0a7aFg7a0a.e0a7aFa7eFa7a0a.e0a7i0a.e0b7cFb7b0a.e0a4b7g0b.c0a4aCa4a8a7e0a4b0a.b0a4aCb4a7e4aCa4aCa0a.a0a"
      "4aCc8a7dCd0a.a0a4aCa4aCa0a7c0a4bCc0b4c0aCa7c4a0a4aCa4aCa0a.a0a4a0c7c4b0a7a4aCa0a.a0a7aFc8a7b4b.a0a7aFa0a.a0aFc0b7b8a4a0aFb7a0a.b0c4aCa7b4b0bFa7a0a.b0a"
      "4aCc0a7a4aCb0c.c0a4aCc0b4aCb0a.e0a4aCa4aCa4a0d.f0a4cCa0a.j0a4cCa0a.i0a7aFb4a6a0a.i0a6d0a.k0d.j" },
    { 24, 18, 0, 6,
      ".k0k.l0b7aFd0aFd7a.j0b7aFf0a7aFc.h0c7bFe0cFa0a.h0b4a0a7bFd0aFb0a.j0b8a0a7cFe8a.k0b8a0a7fFb.k0b6a4a0a7dFa0a4aCa.k0b6a4b0a7c0a4aCb.k0b6b4b0d4aCa.i0g4fCb"
      ".h0b8a6a7a4a0b4bCf.h0b6bFa4c8a4aCa4a0a4aCa.i0b6a7a8c4eCa0a.k0aFa4fCa4aCb.m0d4bCa4aCb.q0c4c.t0c.m" },
    { 24, 16, 0, 0,
      ".m0d.s0a6a4c0d.n0e4cCb0a.l0a7e0a4aCa0bCa0a.j0a7g0a4bCa0b.j0a7cFc7b0a4aCa0a.j0a7cFe7a0a4aCa0a.j0a7bFg0bFb0a.h0b7bFg0bFb0a.g0a6a0a7bFf0bFa0a7a0a.f0a6a7a"
      "0b7bFd0a.a0b.a0a.g0a6a7a0a4a0a7bFb0a.m0a6a4a0a4b0e.m0a6a4d0aCa4aFa8a0a.m0a7aFa0a4b0a7a0b.o0h.i" },
    { 24, 21, 0, 3,
      ".e0e.r0a7e0a.p0a7bFd7a0a.n0a7bFf7a0a.m0a7aFf7aFa0a.m0a7aFh8a0b.k0a7aFd7aFa7c0aCa0d.g0a7cFa7aFa7bFa7bCb4aCb0a.g0a7cFb7aFa7b8a4aCa0a8a0aCa0a.f0c7h0a4a0a"
      "Fa7a0b.f0a4bCb4a8a7d0bFc0b.f0a4aCc8a4a8a4a7b0a.a0aFb0b.f0a4aCb0a4a8a0a4b7a8a0a.a0c.g0a4aCb0c4c0a7a0a.j0b4aCb0a.b0c.a0a.k0a4bCb0a.r0a4e0a.q0a4a0aFb0b.r"
      "0bFc0a.r0bFb0a.t0c.q" },
    { 16, 27, 0, 5,
      ".f0e.j0aFe0a.h0aFg0a.g0aFg0a.f0a7aFa7bFa7bFa0a.f0a7aFg7a0a.e0a7aFa7eFa7a0a.e0a7i0a.f0a7bFb7c0b.e0b7g4b0a.c0a4b0a7e8a4aCb0a.a0a4bCa4a7e4aCc0a.a0a4aCa4a"
      "Ca7d8a4aCa4aCa0b4aCb4b0a7c0a4cCa0b4bCa4a0a4a7cCa0a4c0b4b7a0a4b7c0c4a0a.a0aFa7a0a.a4b7b8aFc7a0a.a0a7aFb0a4a8a7b0bFc0a.a0a7aFa0b4b7b4b0c.c0c4bCa7a0a4aCc"
      "0a.e0a4bCa0b4aCc0a.f0d4bCa4aCa0a.j0a4cCa0a.j0a4d0a.j0a6a4aFb7a0a.j0a6d0a.k0d.b" },
    { 24, 29, 0, 3,
      ".i0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0d.j0a7eFd0b7a0a.j0a7cFa7aFa7b0bFb0a.j0a7a8aFa7c0bCb0b.l0a7b4b0aCd0c.j0a4cCe4b0c.j0a4bCd4d0a4a0a.j0a4bCb8a4b0b"
      "4b7a0a.j0a4d8b0a7b.a0a7a0a.k0a4eCa8a7a0b7a0a.k0a4bCb4aCb7b0a7a0a.k0a4b0a4aCa4a0a8a7a0a7a0a.l0a4dCb0a7a0a7a0a.l0a8a4a0a4bCb0b7a0a.m0a8a4dCb0a7a0a.n0b4c"
      "Cb0a7a0a.o0a4bCc0a7a0a.n0a4cCa4aCa0a7a0a.n0c4cCa0a7a0a.p0a7a4dFa0a.p0a7aFa6aFa6aFa0a.p0a6f0b.p0c7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".h0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0e.i0a7eFd0c7a0a.i0a7cFa7aFa7c0bFb0a.i0a7a8a7e0bCb0b.k0a7c0bCe0c.j0a4dCe4b0b.j0a4b0bCc4e0a.k0a4bCa4b8a0b4b7a0a"
      ".k0a4e0a8a7a.a0a7a0a.l0a4c8a4a0a7a0b7a0a.l0a4c8bCc0a7a0a.l0a8a4a0bCa4aCc0b.m0a4fCb0b.m0a8a4c0aCa4aCa0b.n0a8b0a4aCa4aCa7a0a.o0b4cCa0a7a0a.p4c8a4a0a7a0a"
      ".p4fFa0a.p0a7aFa6aFa6aFa0a.p0a6f0b.p0c7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".h0g.p0aFg0a.n0aFi0a.m0aFi0a.j0dFa7bFa7e0a.j0a7a0bFd7e0a.j0aFb0b7bFa7aFa7c0a.k0b4aCa0b7cFa8a7a0a.j0c4aCc0a4aCa7b0a.k0c4dCa4bCa4aCa0a.j0a4a0a4cCe4aCa0a"
      ".j0a7a4b0b4dCa4aCa0a.j0a7a0a.a7b0a8b4aCc0a.j0a7a0b7a8a4dCb0a.k0a7a0a7b4aCa4cCb0a.k0a7a0a7a8a0a4c0a4aCa0a.k0a7a0a7a0a4eCa0a.l0a7a0b4bCa4a0a4a8a0a.l0a7a"
      "0a4cCa4b8a0a.m0a7a0a4cCa4a0b.n0a7a0a4aCa4aCb0a.o0a7a0a4aCe0a.n0a7a0a4aCb4a0c.n0aFa4bCb7a0a.p0aFa6aFa6aFa7a0a.o0b6f0a.o0a7d0c.q0d.u0b.r" },
    { 24, 27, 0, 5,
      ".i0g.p0aFg0a.n0aFi0a.m0aFi0a.i0eFa7bFa7e0a.i0a7a0cFd7e0a.i0aFb0b7cFa7aFa7c0a.j0b4aCa0b7e8a7a0a.i0c4aCd0b7c0a.j0b4eCb4bCb0a.j0a4eCc0bCb0a.j0a7a4b0b8a4a"
      "Cb4aCa0a.k0a7a0a.a7a8a0a4bCc0a.k0a7a0b7a0a4a8a4aCb0a.l0a7a0a4c8b4aCb0a.l0b4e0b4a8a0a.l0b4cCa4cCa0a.m0b4bCa0a4c8a0a.m0a7a4bCb0a8b0a.n0a7a0a4bCb0b.o0a7a"
      "0a4a8a4aCb.p0aFa4cCc.p0aFa6aFa6aFa7a0a.o0b6f0a.o0a7d0c.q0d.u0b.r" },
    { 24, 30, 0, 2,
      ".k0f.q0aFf0a.p0aFg0a.n0aFi0a.m0aFi0a.m0a7aFa7h0a.l0aFb7h0a.l0a7aFa7aFa7f0a.a0b.h0a7k0b7aFa.h0a7d0a7e0aCb8a7a.h0kCb4a8b.c0e4aCg4aCb4c0b.b0aFa4aCm8a4d0a"
      ".a0aFb4aCc4cCg0a4c0a.b0aFa7a4e8a4aCf4a0d.d0b4gCa4aCd0a.i0a4d0b4cCd0a.j0a4a0b7a0a8b4aCd0a.l0a7b0a4bCe0a.m0b4bCd4aCa0a.m0a4cCa4aCa4bCa0a.l0a4cCa4aCa4a0b"
      "Ca0a.l0a4bCb4b0a4aCb0a.k0a4cCa4b0a4aCc0b.j0a4dCa0a4cCa4aCb0a.h0a4cCa4aCa0a4cCa0a4bCa4a0a.e0b4cCa4aCa4b0c4e7a0a.c0a7a4bCa4aCc0b.a0a8a7b4b6b0a.b0a7b4g0a"
      ".b0a6e0b.c0a6h0a.m" },
    { 24, 30, 0, 2,
      ".f0g.p0aFg0a.n0aFi0a.m0aFi0a.m0aFa7bFa7e0a.m0aFd7e0a.m0a7cFa7aFa7c0a.l0a7aFa7e8a7b0a.l0a7g0d.l0a7e0b4aCb0a.l0a7e4cCc0a.k0a7c0a4bCa4aCa0aCa0a.k0a7c4bCd"
      "0aCa0a.l0a7b0a4aCc0a4aCa0a.l0dCb4aCa0aCb0a.k0aFb4bCb4bCc0a.k0a7b8a4aCa4cCc0a.l0b4d0a4aCb0b.m0a4c0a4aCd0a.m0a4b0a4bCe0a.l0c4aCa4aCc0aCa0a.m0a4aCd4b0aCa"
      "0a.l0a4bCa4aCa0cCc0a.k0a4aCa4aCa4a0a4bCa4a0aCa0a.j0a4aCa4aCa0a4a0a4bCd0c.f0a4bCa4aCa0a4e0a4aCb8a4a0a.d0b4dCa4b0a4a0b4e6a0a.c0a7a4aCa4aCa4aCa4a0a.a0b8b"
      "6a4b6a0b.b0a7b4g0a.b0a6e0b.c0a6h0a.m" },
    { 32, 28, -8, 4,
      ".z.q0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7aFa7bFa7d0a.u0aFe7d0a.u0a7cFb7aFa7b0a.u0a7aFa7d8a7b0a.t0a7g0b4aCa0b.n0e7f0aCf0a.j0c4bCc7fCh0a.h0aFc0b4bCa0a7e4aCa4d"
      "Cb0a.h0aFa7a8a7a0a4aCb4a7e4b0c4aCc0a.h0e4c0a7e4e0aCa4aCa0a.j0a4c0b.a0a7c8a4d0a4cCb0a.i0a4b0a.d0a7b0a4d0a4aFb4aCa0a.j0b.e0a7b0a4bCa4a0a4a7aFb4a0a.q0a7a"
      "0b4bCa4aCa0cFa4a0a.r0b4bCa4aCb4aCa4a0a4a0a.s0a4aCc4b0aCa0aCa0b.r0a4bCc0b4bCd0b.p0a4bCa4aCa4bCb4bCb4a6a0a.o0a4dCa4cCb0a4a8a4a6a0a.o0a4dCb4b0b4a8b4a6a0a"
      ".n0a7a4bCe0b7a8a4b6a0a.n0a7b4fCa0a.a0a6c0a.o0a6h0a.l" },
    { 24, 30, 0, 2,
      ".z.e0g.p0aFg0a.n0aFi0a.m0aFi0a.i0b.b0a7dFa7bFa7a0a.h0aFb0a.a0a7dFe0a.h0a7b0a.a0a7bFa7aFb7c0a.h0a8b0a.a0a7b8a7dFa7a0a.h4bCb0e7g0a.g4bCc0a4bCb0a7e4a0f.a"
      "4cCh7eCf0c4dCf0a7d4aCc4aFb0a.a0b4dCd0a7d4cCb7aFa0a.c0c4cCb0a7c0c4c0c.f0a4aCc8a7cCa0a.a0a4c0a.g0a4dCa7cCa0a.b0c.i0a4cCa7a0aCb0a.n0a4d0aCc0a.n0a4dCd0a.n"
      "0a4dCa4aCc0a.m0a4e0aCd0a.j0c4c0a4bCa4aCb0a.i0a4c0a4b0a4dCc0a.g0a6a4eCa4a0a4cCc0b.f0a6a4cCb0a4b0a4bCa4aCb0a.f0a6a4d0b4gCb0a.g0a6a4a7b8a0b4b0a4cCa4aFa0a"
      ".g0a6d0a.a0b4fFb0a.n0a6h0a.a" },
    { 24, 30, 0, 2,
      ".k0g.p0aFg0a.n0aFi0a.m0aFi0a.m0a7eFa7bFa0a.m0a7eFd0a.m0a7cFa7aFa7c0a.m0a7b8a0c7bFa7a0a.l0d7aFb0a7c0a.k0a4b0aCa0a7aFa0a7c0a.j0a4b0aCc0b4a0a7b0a.j0a4a0a"
      "4aCb4aCb4a0a7b0a.j0a4bCa4aCa4b0b7b0a.k0a4dCa0bCa0a7b0a.k0a4cCa4a0aCb7b0a.m0a4c0aCb0a7a0a.n0dCc0b.o0a4cCd0a.o0a4cCd0a.o0a4cCe0a.m0a4b0a4bCd0a.m0a4b0a4b"
      "Ca4aCc0a.k0a4d0a4cCc0a.h0d4cCb0a4bCc0a.g0a6a4eCb0a4a0a4aCa4aCa0a.g0a6a4bCb4a0a4c0a4aCa4aCb0a.f0a6a4d0a4fCa4aCb0a.g0a6a4a7b8a0d4a0a4cCaFa0a.g0a6d0a.b0a"
      "4fFb0a.n0a6h0a.b" },
    { 32, 27, 0, 5,
      ".o0g.x0aFg0a.v0a7aFh0a.u0a7aFh0a.t0a7hFa7a0a.t0a7hFb0a.t0a7fFa7aFa7a0a.t0a7k0a.s0b7e0a7d0a.p0c4gCa7d0a.n0bCd4cCe4b0f.i0aCc4a8a4cCn0b.g0a4c8a4cCc4hCb4a"
      "7aFb0a.g0a4b0a4p0a8aFb0a.h0c4fCa0d4f0a7aFa0a.i0a8a4eCa0a8a7b0e4b0c.j0a4dCa4aCa0a7b0a.e0a4c0a.i0b4dCa4bCa0b.g0c.j0a4b0a4cCa4aCb0a.q0c4d0b4bCd0a.n0b4fCb"
      "0a4a0aCa4aCb0a.m0a6a4e0aCb0a4cCa4aCb0a.m0a6a4dCa0b4c0a4cCa0a.n0a6a4d0a4e0aCa4aCb0a.o0a6a4a7b8a0b4c0aCa4cFa0a.o0a6d0a.a0b4fFb0a.v0a6h0a.j" },
    { 24, 32, 0, 0,
      ".k0g.p0aFg0a.n0aFi0c.k0aFi0aFb0a.j0aFa7bFa7e0aFa7a0a.j0aFd7e0aFaCa0a.j0a7cFa7aFa7c0bCb0a.h0a7aFa7e8a7b0a4aCb0a.h0a7g0c4aCc0a.h0a7e0b4a0a4bCa4aCa0a.h0a"
      "7d8a4aCc4bCa4a0a.i0a7d4aCd0a4c0a.i0a7c4a8a4aCd0c.k0a7b8a0a4bCc0a.l0e4cCc0a.k0a7c4dCb4a0a.l0a7aFb4aCd4b0a.m0c4dCa4a0a.m0a4b0b4bCa4a0a4a0a.k0a4d0b4b0a4a"
      "Ca0a.k0a4bCa4aCa0c4aCb0a.k0a4bCb0b4bCc4a0a.j0a4cCa0a4a0a4bCc0a.j0a4cCa0a4dCa4aCa0b.j0a4aCa4aCa4b0aCa4bCb4a0a.i0a4bCb0a4b0aCa4aCb4a6a0a.i0a4bCa7a4cCb4a"
      "Ca4a6a0a.i0a4c7a6a4a0a4aCa4c6a0a.i0a7aFa7a6a0b.a0a4d6a0a.j0a6b0a.c0a4cFa6a0a.k0b.d0a7aFa6b0a.s0d.c" },
    { 24, 31, 0, 1,
      ".h0g.p0aFg0a.n0aFi0a.m0aFi0a.m0aFa7bFa7e0a.m0aFd7e0a.m0a7cFa7aFa7c0a.l0a7aFa7e8a7b0a.l0a7g0d.l0a7f0a4aCb0b.j0b7f4aCe0b.f0b4aCa0a7d0aCh0c.b0a4bCb4a7d4a"
      "Cc4cCa4aCa4a7a0b7aFa4aCa4b7d4bCc0a4dFb0bFb0a4c0a7c4bCb4a8a0b4a0aFb0b7a0b4b0a.a0a7b4aCd0a.a0a4b0c.a0c4b0a.a0a7a0a4bCc4a0a.a0a4c0a.b0a4b0a.c0a4cCd4a0a.a"
      "0c.d0b.d0a4aCa4aCe0a.m0a4bCc4aCd0a.l0a4aCc4dCb0a.k0a4aCd0a4bCd0c.h0a4aCc0a4a0a4dCc4a0a.g0a4aCa4aCa0a4eCdFa0a.g0a4aCa4aCa0a4aCb0b4aCb4a6a0a.h0a4bCa4cCa"
      "4f6a0a.h0a4bCa7a4a0cCa4d6a0a.h0a4cFa6a0a.b0b7aFa6a0a.i0a4c6a0a.e0c.j0a7aFa6a0a.t0c.l" },
    { 24, 32, 0, 0,
      ".g0g.p0aFg0a.i0c.b0aFi0a.h7aFb0a.a0aFi0a.hFc0c7dFa7bFa7a0a.h7aFa0a7a0b7dFe0a.h0d.a0a7bFa7aFb7c0f.c4c0a.a0a7b8a7dFa7a4aCe0a.b4bCa4a0e7g4bCa4aFb0a.a0a4b"
      "Cb0a4d7f4cCa7aFb0a.a0a4bCb0a4aCb4a7e0a4c0bFa0a.a0a4dCd4a7e0c4b0b.c0a4bCf8a7d0a.b0a4b0a.d0b4cCc0a7c0b.c0b.g0b4cCa0a7c4a0a.n0a4aCb4a7cCa0a.n0a4bCb7a0aCb"
      "0a.n0a4bCf0a.n0a4bCg0a.l0a4cCb4aCd0a.l0a4bCc4bCd0a.j0a4cCb4a0a4bCc0a.j0a4aCa4aCa4b0bCd0a.i0b4aCc4a0a4a0aCa4aCa4a0a.h0a4cCb4a0a4a0aCb4aCa0a.h0a4cCa4aCa"
      "0a4bCb4aCb0a.h0a6a4aCb4aCa4eCb0a.i0a6a4aCa4aCa4c0a6a4d0a.h0a6a4cCa4a0b.a0a6a7aFb0a.i0a6a7aFb0a.d0a6c0a.i0a6d0a.e0c.k0d.p" },
    { 32, 30, 0, 2,
      ".l0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7eFa7bFa0a.u0a7eFd0a.u0a7cFa7aFa7c0a.s0c7b8a7eFa7a0a.q0a4c0d7f0a.p0a8a4h0b7c0a.a0c.l0a8d4bCe0eCc0d.i0a8a0a4bCm0aFd0a.i"
      "0b4aCb8a4eCd4b0a7aFb0a.j0a8a4aCc8a0c4dCb4a0d.k0a4cCc4a0a8a0d4c0a4a0a.k0a4bCf0a7b0a.b0b4c0a.i0b4dCd0a7b0a.e0c.h0b4cCd4a0a4b0bCa0a.n0a4bCe4a0c4aCd0a.m0a"
      "6a4cCc0a4d0a4bCc0a.l0a6a4aCc4a0b4aCa4c0a4aCa4aCa0a.l0a6a4c0a4cCa0b4aCa4bCa4aCb0a.k0a6a7aFb0e.b0a4aCa4dCa0a.k0a6d0a.g0c4cCa0a.l0d.j0a6a4c0a.z.a0a7a4c0a"
      ".z0a6a7aFb0a.z.a0a6c0a.z.b0c.z.p" },
    { 24, 34, 0, 0,
      ".f0b.u0a7aFa0a.c0e.l0aFa0a.c0aFe0a.j0bFb0a.a0aFg0a.h0a4a0a7aFa0a.a0aFg0a.h0a4a0cCa0a7aFg0b.g0a4bCc0a7aFa7bFa7bFa7a0a.h0a4bCb0a7aFg7a0a.i0a4aCb0a7i0a.i"
      "0a4aCb0b7cFb7b0a.j0a4bCb0a7g0a.k0a4aCb4a0a7e8a0a.k0a4aCa4aCa0a7e0aCa0a.k0a4bCa0a7d0aCc0a.j0a4bCa4a7dCa4aCc0a.i0a4cCa7d4bCa4aCb0a.i0a4bCa8a7b0a4a0a4bCb"
      "0a.i0a4bCa0a7b4a0b4cCa4a0a.h0a4bCa4a7b4a0b4a7aFbCb.h0a4bCb7aCa4a0b4a0bFbCa.h0a4bCb4aCc0b4a0a7aFaCa.h0a4aCc4bCa4aCa0f.g0a4bCb4a0a4cCb0b4b0a.g0a4bCb4a0b"
      "4bCb0a.a0b.h0a4aCc4c0a4aCa4aCa0a.j0a4aCa4aCa4c0a4cCa0a.j0a4aCa4b0a4c0a4bCa0a.j0a4aCa4c0c6a4d0a.h0a4bCa4b0a.c0a6a4aFb0a.h0a4bCa4aFa0a.d0a6c0a.h0a4dFa0a"
      ".e0c.i0a4cFa6a0a.r0a6c0a.t0c.m" },
    { 32, 29, 0, 2,
      ".m0e.z0aFe0a.x0aFg0a.w0aFg0a.v0a7aFg0b.u0a7aFa7bFa7bFa7a0a.u0a7aFg7a0a.u0a7i0g.p0a7cFb7b0bCc4aFb0a.o0a7g0aCc4a0a7bFa0a.m0a4a0a7e8a0a4d0dFa0a.l0a4b0a7e"
      "4b0b4b0b4a0a.l0a4bCa0a7d0a4a0a.b0a4c0a.m0a4bCa4a7dCa4a0a.c0c.n0a4cCa7d4b0a.t0a4aCa4aCa8a7b0a4bCa0a.s0a4bCb0a7b4a0aCb4a0a.r0a4bCb4a0a7a4a0aCb4a0a.s0a4a"
      "Ca0bCa0a4a0aCc4a0a.r0a4a8aFb0cCa4aCc0a.r0a4a0a7aFa7a0bCa0a4aCc0a.q0a4a0a7a0c4b0a4aCa4aCa4a0a.p0b4b0a4a0a4c0a4bCa4a0a.o0a4b0dCa4fCa4a0a.n0a4dCb4b0d7aFa"
      "4a6a0a.n0b4e0b.c0a6c0a.p0a6a4aFa7a0a.f0c.r0a6c0a.z.b0c.r" },
    { 24, 32, 8, 0,
      ".z.h0g.p0aFg0a.b0c.i0aFi0bFb0b.h0aFi0bFc0a.h0aFa7bFa7e0b8a7aFa0a.h0aFd7e0a4c0b.h0a7cFa7aFa7c0a4cCa0a.c0a.d7aFa7e8a7b0a4aCc0a.b0aFa0b.b7g0c4aCd0a.b0aFb"
      "7a0a.a7c0d4bCe0a.c0aFc0b7a0a4bCh0b.c0b7b0a4bCj4a0a.e0a4a0a8a4aCj4a0b.f0a4kCc0a.i0a4e8c4aCc0a.k0d8a4cCd0a.n0a4a8b4bCb0a.n0a4cCd0a.n0a4cCd4a0a.n0a4aCd4a"
      "0b.n0a4dCa4a0a4a0a.n0a4cCa4a0a4a0a.o0a4cCb0a4a0a.o0a4cCb0b.p0a4cCa4a0b.o0a4a0a4e0a.o0a4f6a0a.p0a7a4b6b0a.q0a6c0b.s0c.z.o" },
    { 24, 31, 0, 1,
      ".l0a.v0aFa.f0a.n0aFb.fFa0a.m0aFb.fFa0a.m0aFa7a.f7a0a.m0aFb.f7a0a.m0a7b.f7a0a.l0a7aFa7a.f7a0a.l0a7c.f0a.g0g7c0a4bCb0c.e0a7aFb4bCb7c0a4eCb0a.c0a7aFc7a4b"
      "Ca7c0b4cCd0a.c0cFb0a4b0a7b.b0a4eCa0a.e0d4c7b.c0b4bCb0a.f0a4d0a8a7a.d0a4aCd0a.f0f7a.c0a4dCb0a.k0a7a.b0a4bCe0a.l0a.a0a4dCd0a.n0a4bCd4a0a.n0a4bCb4b0b.o0a"
      "4bCb4a0a.q0a4bCb0b.r0a4bCb4a0a.q0b4aCa4aCa4a0a.r0a4aCa4aCa4a0a.q0a4d6a0a.p0a7a4c6a0a.q0a6d0a.s0d.z.z" },
    { 32, 32, -8, 0,
      ".z.u0g.x0aFg0a.v0aFi0a.p0b.c0aFi0a.c0a.k0aFb0a.b0a7eFa7bFa0a.b0aFa0a.j0aFb0b.a0a7eFd0a.b0aFa0a.j0aFb0aCa0b7cFa7aFa7c0a.b0aFa0a.i0b7aFa0aCa0b7a8aFa7eFa"
      "7a0a.b0a.j0a4a0a8a4aCa0a.a0c7g0a.m0a4dCb0a4aCb0c7e0a.m0a4cCc4bCa4c0a7d0a.n0b4bCi7d0a.p0a4dCf7d0a.q0c4dCc7c0a.u0d4aCb0a7b0a.w0a4bCa4aCa7bCa0a.w0a4cCa7a"
      "Cb0a.w0a4dCc0a.w0b4dCc0a.w0c4cCb0a.x0a4a0a4bCc0a.x0a4a0a4aCa4aCa0a.x0a4a0a4cCa0a.x0a4a0a4bCa4a0a.x0c4c0a.y0a6a4cCa0a.y0a6a4d0a.z0a6a4cFa0a.z0a6cFa0a.z"
      ".a0d.z.k" },
    { 32, 32, 8, 0,
      ".z.n0g.x0aFg0a.v0aFi0a.u0aFi0a.u0a7eFa7bFa0a.u0a7eFd0a.u0a7cFa7aFa7c0a.u0a7a8aFa7eFa7a0a.t0d7g0f.n0a4d0gCf0d.i0a4cCn0aFd0a.h0a4dCj4aCa4a0a7aFb0a.h0a4c"
      "Cb8aCa4iCa4a0d.i0a4cCb4a8b0f4d0a4a0a.j0a4cCa4d0a.e0b4c0a.k0a4dCa4b0a.h0c.l0a4dCa4a0a.y0a4a0aCc0a.y0a4cCc0a.x0b4bCa4aCb0a.w0a4a0a4cCc0a.v0b4a0a4bCc0a.v"
      "0a4a0a4a0a4aCc0a.v0a4a0b4bCb0a.x0b4bCb0a.y0a4bCb0a.z0a6a4d0a.z0a6a4bFb0a.z0a6d0a.z.a0d.z.z" },
    { 24, 32, 0, 0,
      ".z.f0f.m0b.b0aFf0a.k0aFb0bFh0a.i0aFc0aFi0a.c0a.e0a7aFa0b7bFg7a.b0aFa0a.c0a4a0c4a7bFg7a.b0aFa0a.c0a4e7dFa7bFa7b.b0aFa0a.d0a4aCc7dFe7a.c0a.f0a4bCa0a7dFa"
      "7d.k0a4aCb0b7dFa7b.k0a4bCb8b7e0a.l0a4bCb4b7d0a.m0a4bCc8a7cCa0a.m0a4cCa0a7cCa0a.n0c4aCa7cCa0a.o0a4bCa7b0aCb0a.o0a4b7bCc0a.p0a4a7a0aCc0a.q0c4aCc0a.q0a4b"
      "Cc0a.q0b4aCa4aCb0a.p0a4a0a4bCb0a.p0a4a0a4bCb0a.p0a4a0a4bCa4a0a.q0a4cCa0a.q0a4dCa0a.q0a6a4cCa0a.r0a6a4cFa0a.r0a6d0a.s0d.z.c" },
    { 24, 29, 0, 3,
      ".h0f.q0aFf0a.d0a.j0aFh0a.b0aFa0a.h0aFi0a.b0aFa0a.h0a7bFg7a.b0aFa0a.h0a7bFg7a.c0a.i0a7dFa7bFa7b.m0a7dFe7a.n0a7dFa7d.o0b7dFa7b.n0a4a8b7e0a.m0a4d0a7dCa.m"
      "0a4aCd8a7cCa.m0a4aCa4bCa0a7cCb0a.k0a4aCa4a0a4aCa7cCb0a.k0a4aCb0bCa7b0aCc0a.j0a4aCb0b4a7bCa4bCb0a.i0a4aCc0a4a7a0aCa4bCb0a.i0a4aCa4aCb0b4b0a4aCc0a.g0a4c"
      "Ca4aCa0d4bCc0a.g0a4c0bCa0a.a0b4aCc0a.i0a4a7aFb0a.b0a4bCb0a.k0bFb0a.a0b4aCa4aCa0a.l0a7aFa0b6a4bCb0a.m0a7a0a.a0a6a4cCa0a.n0a.c0a6a4cFa0a.r0a6d0a.s0d.z.d" },
    { 24, 32, 8, 0,
      ".z.i0f.q0aFf0a.b0b.k0aFg7a0bFb0a.i0aFg7c0aFc0a.h0aFe7e0a8a7aFa0a.h0a7bFb7f0a4bCa0a.h0aFd7f0a4bCa0a.c0a.d0a7j4aCc0a.b0aFa0b.c0aFa7g0aCc0a.c0aFb7a0a.b0a"
      "7c0eCc0a.c0bFc4a0c4dCa4aCc0b.c0a4a0a7b0a4aCl0a.d0a4gCi0b.f0a4bCd4eCc0a.i0a4e8c4aCc0a.k0d8a4eCb0a.n0a4a8b4aCc0a.n0a4cCc4a0a.n0a4cCd4a0a.n0a4bCc4a0b.n0a"
      "4dCa4a0a4a0a.n0a4cCa4a0a4a0a.o0a4cCb0a4a0a.o0a4dCa0b.q0a4dCa0a.q0a8a4d0a.p0a4e6a0a.p0a7a4b6b0a.q0a6c0b.s0c.z.o" },
    { 24, 29, 8, 3,
      ".z.b0a.f0f.j0aFa0a.d0aFf0a.i0aFb0b.a0aFg7a0a.g0bFb0aCa0aFg7c0a.f0a4a0aFaCb0aFe7e0a.f0a4cCb0a7bFb7f0a.f0a4cCb0aFd7f0a.g0a4cCb0a7i0a.h0a4cCa4a0a7g0a.j0a"
      "4aCa4aCa4aCb0e.l0a4aCg4b0b.k0a4bCh4a0a.l0a4aCc4cCc0a.l0a4bCa4c8a4aCb0a.k0a4bCb4b8b4aCb0a.j0a4cCa4a8c0a4aCb0a.i0a4cCe0b4aCb0a.h0a4cCd4a0b4bCb0a.h0a4bCc"
      "4a0c4bCb0a.i0a4bCb0b4a0b4a0aCb0a.j0a4bCc0a.a0b7a0aCa0a.j0a4cCc0a.a0a7aFa0a.l0a4bCa4b0a.a0a7aFa0a.k0a4bCa4b6a0a.b0aFa0a.k0a7a4b6b0a.d0a.l0a7a6b0b.s0c.z"
      ".n" },
    // ---- skin 6: yellow suit ----
    { 24, 32, 0, 0,
      ".i0e.r0dCb0a.p0dCa0bCa0a.o0dCa0bCa0a.n0fCb0c.m0b8a0a8e0b.m0b8a0aFa2a8aFa2a8a0a.m0b8a0a7c8a7a8a0a.m0b8a0a7e8a0a.m0b8a0a7b8a7b8a0a.n0c7d0b.p0a8b7b8a0a.p"
      "0a6cEc6a0a.o0a6aEa6dEa0a.n0a6aEg0a.n0a6aEb0aEd0a.n0a6aEb0aEd0a.n0a6aEb0a6aEc0a.n0a6aEb0a6aEb6a0a.o0a6aEb6d7a0a.n0a6a7c0a6aEa0a7a0a.n0a8a7b0a6aEa0a8a0a"
      ".n0c8aEa6aEa0b.o0a6bEb6aEa0a.p0a6bEb6aEa0a.p0a6bEb6aEa0a.p0a6bEb6aEa0a.p0a6bEb6aEa0a.p0a6bEb6b0b.o0a6bEb6aEc0a.m0a6bEd6aEb0a.l0a6bEe0a.i" },
    { 24, 30, 0, 1,
      ".o0e.r0fCa.p0fCa0aCa.n0gCa0aCa.n0hCa0a.m0e8a0c8a0a.m0d8a0b8a7a0a.n0d8a0a8aFa2a7a0a.m0d8a0a8a7b0a.n0d8a0a8a7b0a.o0e8c0a.n0d6aEa0c.n0a6bEc6b0a.o0a6aEf0a"
      ".n0a6aEb0a6aEc0a.n0a6aEb0a6aEc0a.n0a6aEb0bEb0a7a0a.m0a6bEc0c8a0a.n0a6bEb7b0b.o0b6b7c0a.o0a6b0b8c0b.n0b6a0a6a0cEb0a.l0a6b0a6cEd0a.l0a6eEd0a.m0a6aEf0b.l"
      "0c6aEb0d.m0a6b0a6aEc0a.o0a6c0a6aEb0a.o0a6d0d.p0a6cEa6aEa0a.j" },
    { 24, 30, 0, 2,
      ".m0f.q0fCa0a.o0fCa0aCa0a.n0fCa0aCa0a.m0hCa0b.m0d8a0f.l0d8a0c8b0b.l0d8a0a8aFa2a7b0a.l0d8a0a8a7c0a.m0d8a0a8a7c0a.n0f8c0a.l0b6cEb7a0c.k0bEe6bEb0c.i0a6aEh"
      "6b8a7b0a.h0a6aEa6b0a6aEe8a7b0a.h0a6aEb8a6bEd0a8b7a0a.h0a6bEb6aEe0a6a0b.j0a8a0a7a6aEd0c.l0a8a7b6b0a6aEa0a.o0cEc0b.l0e6cEc0b.j0a6e0a6cEd0a.i0a6e0b6cEd0a"
      ".h0a6c0a6b0b6cEc0a.h0a6cEa0c.a0a6bEc0a.i0a6aEa6aEa0a.b0a6bEb0a.k0a6aEa0a.c0a6aEc0a.l0b.c0a6bEd0a.o0a6dEd0a.m0a6cEf0a.e" },
    { 24, 32, 0, 0,
      ".k0e.r0fCa.p0fCa0aCa.n0gCa0aCa.n0hCa0a.m0e8a0c8a0a.m0d8a0b8a7a0a.n0d8a0a8aFa2a7a0a.m0d8a0a8a7b0a.n0d8a0a8a7b0a.o0e8c0a.n0a6cEa7a0c.n0a6aEc6c0a.o0aEg0a"
      ".n0a6aEb0aEd0a.n0a6aEb0aEc0a.o0a6aEb0a6aEb0a.o0a6bEb6aEb0a.o0a6bEb0d.p0a6bEb7b0a.p0c8a7c0a.o0a6b0b8c0a.o0c6b0cEa0a.l0d6cEa6aEb0a.k0a6b0b6aEc6b0a.l0a6b"
      "0a6bEc0b.n0a8a6bEb6a0a.o0a6f0a.p0a6b8a6b0b.p0a6bEa6aEb0a.q0a6bEd0a.q0a6aEd0a.m" },
    { 24, 29, 0, 2,
      ".m0f.q0gCa.o0gCa0a.o0gCa0a.n0iCa.n0f8a0c.n0e8a0d.n0e8a0a8a7a0a.n0e8a0a8a7a0a.n0e8a0a8b0a.k0l.a0b.g0b6c8bEc6a0a.b0a7b0a.e0a6iEb6a0bEa8a7a0a.e0a6b0b8a6e"
      "Eb0aEb6a8a0a.f0a6b0a8b6eEb6b0b.h0c8a6c0a6e0b.k0a8a6cEa0e.m0a6cEb0a.q0a6e0a.q0a6bEc0a.p0a6bEe0a.m0c6bEb0a6aEb0a.k0a8a6cEb6a0a6bEb0a.i0a6dEb6eEb0a.i0a6f"
      "0b6dEa0a.i0a6bEb0b.a0a6dEa0a.i0a6cEa0a.a0b6eEa0a.i0a6aEa6a0b6dEe0a.i0c.b0a6cEe0a.d" },
    { 24, 31, 0, 0,
      ".h0f.q0fCb.o0fCa0bCa.n0fCa0bCa.m0hCb0a.m0d8a0f.m0c8a0c8b0a.n0c8a0a8aFa2a7b0a.m0c8a0a8a7c0g.h0c8a0a8a7c0aEd7b0a.f0g8c0a6c7a8a7b0a.d0a6b0d8a7a8a6a0g7a0a"
      ".c0a6aEd6eEa0a.f0a.c0a6aEj6a0a.j0a6aEb0a6aEg0a.i0a6aEb0b6bEf0a.i0a6aEb8a0b6bEc6b0a.i0a6bEb0b8a6dEc0a.i0a6b7b0a6bEg0a.h0a8a7a8b6bEh0a.h0a7b0b6aEj0a.h0c"
      "6bEd0a6aEd0a.j0a6aEd6a.a0a6aEc0a.i0b6aEc6a.a0b6d0a.h0a6bEc6a.a0a6a8a6c0a.h0a6cEc0a.a6f0a.h0a6aEa6aEb6a.b0a6bEb0a.i0a6aEd0a.b0a6bEc0a.i6bEc0a.c0a6aEc0a"
      ".i0a6aEc0a.d0a6aEa6a0a.j0a6b0a.q" },
    { 24, 31, 0, 0,
      ".h0f.q0dCb0b.o0dCa0bCa0b.n0dCa0bCa0b.m0c8a0bCb0a8a0a.m0b8a0a8e0a8a.m0b8a0aFa2a7aFa2a0a8a.m0b8a0a7c8a7a0a8a.m0b8a0a7e0a8a.m0b8a0a7b8a7b0a8a.l0e8a7c8a0c"
      ".i0b6aEb6b7a8c0a6c0b.f0b6aEd6bEc6a0a6bEb0a.d0a6a0b8aEa6bEb6cEa6a0a6aEa7b0a.c0a7d0a6cEe6a0d7b0a.b0a7a8b0c6bEf0a.c0a7a0a.b0a7a0b.c0a6aEf0a.d0a.c0b.e0a6b"
      "Ee0a.o0a6aEf0a.k0a.b0a6bEg0a.i0a6a0b6bEc6bEc0a.h0a6b0a6bEc6a0a6bEc0a.g0a6cEe0a.a0a6aEc0a.f0a6cEe0d6aEc0a.f0a6dEb0c6b0aEd0a.f0a6bEa6b0a.c0a6cEb0a.h6bEc"
      "0a.c0a6e0a.h0a6aEc0a.c0a6bEb0a.j6bEb0a.c0a6bEb0a.k0c.e6bEb0a.s0a6bEa.i" },
    { 24, 31, 0, 0,
      ".n0d.r0g.p0i.n0gCa0b.m0gCa0aCa0a.m0d8a0bCa0aCa0a.l0d8a0a7a0bCa0a.m0c8a0aFa2a7a8a0a8a.i0f8a0a7e0a8a.g0cEb6a0b8a0a7a8a7b0a8a.g0a7c0aEc0b8b7b8a0b.f0a8a7b"
      "8a0a6aEc6a7aEa0c8aEa6a0a.d0a8a0e6bEb6dEe0a.d0a.e0a6aEg6bEc0a.j0bEf0a8a6bEa0b.i0a6bEd0a.a0a8a6a7b0a.h0a6bEe0a.b0a7a8a7a8a0a.f0a6aEg6a0a.b0c8a0a.d0b6aEe"
      "6aEc6a0a.d0a.d0a6a0a6aEd6cEc6a0a.h0a6dEb6a0a6cEc0a.g0a6g0a.a0b6bEb0a.g0a6bEa6c0a.d0a6bEb0a.f0a6bEb0a.e0b6bEb0a.f0a6aEc0a.e0a6a0a6bEa0a.f0a6bEb0a.e0a6e"
      "0a.g0d.g0a6aEc0a.r0a6aEc0a.r0a6aEc0a.s0a6aEb0a.t0c.e" },
    { 24, 32, 0, 0,
      ".h0f.q0bCb0d.p0aCa0bCa0d.n0bCa0bCa0d.n0cCb0b8a0c.m0a8f0a8a0b.m0a8a2aFa8a2aFa0a8a0b.m0a8a7a8a7c0a8a0b.m0a8a7e0a8a0b.m0a8b7a8a7b0a8a0b.n0c7c0d.o0b8e0a.p"
      "0a6cEc6a0a.o0a6dEc0a.o0a6eEc0a.n0a6c0a6aEc0a.n0a6d0a6aEb0a.n0a6d0a6aEb0a.n0a8a6c0a6aEa6a0a.m0a7a6d8aEb0b.l0a7a0a6c7c8a0a.m0a8a0a6a0a6a7b8b0a.n0b6a0a6a"
      "8a0b8a0a.o0a6a0a6bEb0a.p0a6a0a6bEb0a.p0a6a0a6bEb0a.p0a6a0a6bEb0a.n0e6bEb0a.m0a8a6c0a6bEb0a.m0a6b0a6eEb0a.n0a6bEf0a.n0a6aEg0a.g" },
    { 24, 30, 0, 1,
      ".d0e.rCa0f.pCa0aCa0f.oCa0aCa0g.n0aCa0h.n0a8a0c8a0e.n0a7a8a0b8a0d.m0a7a2aFa8a0a8a0d.n0a7b8a0a8a0d.n0a7b8a0a8a0d.n0a8c0e.p0cEa6a0d.p0a6cEd0a.o0a6eEc0a.n"
      "0a6c0a6bEb0a.n0a6d0a6aEb0a.m0aFa0a6c0a6aEb0a.m0a7a0a6b0b6aEb0a.n0d6bEb6a0a.o0aFb7aEb6a0a.o0bFc6b0aEa0a.m0a6a0a7c0bEa6a0a.m0a6b0cEd0a.n0a6cEc6aEb0a.n0b"
      "6d8aEa6a0a.p0dEb6a0b.q0a6aEb6a0aEa0a.p0a6c0aEb6a0a.p0a6a0aEb6a0a.p0a6e0a.g" },
    { 24, 30, 0, 2,
      ".e0e.r0aCa0e.p0aCa0aCa0e.o0aCa0aCa0e.o0bCa0g.n0f8a0c.o0a8b0c8a0c.m0a7b2aFa8a0a8a0c.n0a7c8a0a8a0c.n0a7c8a0a8a0c.n0a8c0g.n0c7a6bEd0b.k0c6cEg0b.h0a8a7b6e"
      "0aEb6aEb6a0a.g0a8a7b8a6e8a0a8bEb0a.g0a8a7b0a8a6e0a8a6aEb0a.h0b8a0a8a6eEa0a8aEa6a0a.j0c8b6c0a7bEa6a0a.m0b8c0a7b8a0a.n0a6dEa0c.n0a6dEb0b.n0a6dEb6b0e.i0a"
      "6dEa6b0aEc0aEb0a.h0a6bEa6a0a6a0a6a0aEa0a6aEa6a0a.i0a6aEc0d6a8aEb6a0a.i0a6bEb0a.a0b6bEa6a0a.i0b6cEb0a.a0b6b0a.i0a6cEe0a.b0b.i0a6bEh.m0a6i0a.i" },
    { 24, 32, 0, 0,
      ".h0e.rCa0f.pCa0aCa0f.oCa0aCa0g.n0aCa0h.n0a8a0c8a0e.n0a7a8a0b8a0d.m0a7a2aFa8a0a8a0d.n0a7b8a0a8a0d.n0a7b8a0a8a0d.n0a8c0e.p0cEa6a0e.o0a6cEd6a0a.n0a6dEd0a"
      ".n0a6d0a6aEc0a.n0a6d0a6aEb0a.n0a6d0a6bEa0a.n0a6c0b6aEb0a.n0d6aEc6a0a.n0a7b8aEb6b0a.n0b7c6b0b.o0b8c0bEb0a.n0a6a0cEc0b.n0a6dEc0d.m0a6cEc0b6aEa0a.m0b6bEc"
      "0a6aEa0a.o0a6aEd0b.q0a6aEc0a.r0b6aEc0a.p0a6dEc0a.n0a6bEe0a.o0a6aEe0a.d" },
    { 24, 29, 0, 2,
      ".e0f.qCa0g.p0aCa0g.o0aCa0g.oCa0i.n0c8a0f.n0d8a0e.n0a7a8a0a8a0e.n0a7a8a0a8a0e.n0a8b0a8a0e.l0b.a0l.h0a7b0a.b0a6cEa6bEc0b.f0a7c0b6bEf6cEa0a.e0a8b6aEa0a6a"
      "Eg0b6aEa0a.f0a6bEj0a8a6a0a.h0b6bEb6a0a6aEc0c.k0a6b0b6bEc0a.n0d6bEc0a.q0a6f0a.p0a6cEc6a0a.n0a6dEc6a0a.m0a6c0a6aEb6a0c.l0a6c0a6bEe0a.k0a6gEe0a.j0a6d0b6d"
      "Eb0a.i0b6bEa6a0a.a0b6aEc0a.h0a6eEa0a.a0a6bEb6a0a.g0a6cEa6aEa6a0a.a0a6d0a.h0a6g0a.b0d.e" },
    { 24, 31, 0, 0,
      ".iCb0e.pCa0bCa0e.oCa0bCa0f.n0aCb0g.n0f8a0d.n0a8b0c8a0c.m0a7b2aFa8a0a8a0c.h0g7c8a0a8a0c.g0a7c6aEb0a7c8a0a8a0c.f0a7b8a7a8a6b0a8c0h.d0a7a0g6a8a7a8a0d6aEa"
      "0a.e0a.f0a6gEd0a.k0a6hEd0a.j0a6h0a6aEb0a.j0a6gEa0b6aEa6a0a.i0a8a6dEb0b6bEa6a0a.h0a6bEe0a.a0a6aEb6a0a.g0a6bEg0a7c6a0a.h0a6bEh8b7b0a.g0a6bEc6bEd0b7b0a.g"
      "0a6bEc0a6aEe0c.h0a6bEb0b6bEd0a.j0a6cEa0a.a0a6bEc0b.j0a6bEb0a.a0a6aEd6a0a.i0a6cEb0a.a0a6aEe0a.i0b6aEb0a.a0a6dEb0a.i0a6aEc0a.b0b6bEb0a.i0a6aEb0a.c0a6cEb"
      "0a.j0c.d0a6cEb0a.q0a6bEb0a.s0d.c" },
    { 24, 30, 0, 0,
      ".k0e.r0aCb0d.p0aCa0bCa0d.o0aCa0bCa0d.n0a8a0aCb0b8a0c.m8a0a8e0d.m8a0a2aFa7a2aFa0a8a0b.m8a0a7a8a7c0a8a0b.m8a0a7e0a8a0b.m8a0a7b8a7b0a8a0b.l0c8a7c8a0f.h0b"
      "6d8c0a6bEc0b.f0a6bEb6cEb6bEe6a0a.d0a7c0a6a0a8a6jEa6a0a.b0a7b8a7a0c8a6fEa0a6a7c0a.b0a7a0c.b0a6fEa0a.a0a8b7a0a.c0a.d0a8a6eEa0a.c0b7a0a.h0a6cEd0b.d0a.i0a"
      "6aEg0b.l0a6bEc6aEd0a.l0a6aEc6cEc0c.i0a6bEc0a6bEd0aEa0a.h0a6aEc0a.a0a6dEd0a.g0a6aEc0a.b0a6dEc0a.g0a6bEb0a.c0b6cEb0a.h0a6bEb0a.d0a6bEb0a.h0a6bEb0a.d0a6c"
      "Ea0a.h0a6bEb0a.e6c0a.i0a6bEb.g0b.k6c0a.l" },
    { 24, 31, 0, 0,
      ".z.f0e.r0g.p0i.o0bCa0f.o0aCa0aCa0f.n0aCa0aCa0a8a0d.n0bCa0a7a0a8a0c.n8a0a8a7a2aFa0a8a0c.m8a0a7e0a8a0e.k8a0a7b8a7a0a8a0bEc0a.j0b8a7b8b0aEf0a.g0a6aEa8a0c"
      "6a7a6aEa6cEa7b0a.e0a6aEa6cEd6aEa6a0b8a7b0a.d0a6a8a6b8a6dEc6a0a.a0c.d0b8a0a6a0a8a6dEc0a.i0a8a7a8a0a.a0a8a6dEb0a.h0a8a7a8a7a0a.a0a8b6aEd0a.h0a8a0c.a0a6b"
      "Ef0a.i0a.c0a6aEh0a.l0a6aEd6bEd0b.i0a6aEb6c0a6bEe0a.h0a6aEa6b0b.a0a6aEb6aEb0a.g0a6bEa6a0a.d0a6cEb0a.g0a6d0a.e0a6bEb0a.g0a6c0a.f0a6bEb0a.g0a6cEa0a.f6aEb"
      "0a.g0a6dEa0a.g0b.h0a6bEc0a.q6cEb0a.r0a6aEb0a.q" },
    { 24, 30, 0, 2,
      ".i0aCa0bCa0a.q0a8a0aCb0a8a0a.p0a8f0a.o0a8aFa2a7b2aFa8a0a.n0a8a7c8a7b8a0a.n0a8a7f8a0a.n0a8a7c8a7b8a0a.n0a8b7d8b0a.n0b8f0b.o0b8d0b.o0a6aEf6a0a.m0a6aEi0a"
      ".l0aEj0a.k0a6aEa8a6aEe8aEb0a.j0a6aEa8a6aEe8a6aEa0a.j0a6aEa0a6aEd6a0a6aEa0a.j0a6aEa0a6bEc6a0a6aEa0a.j0a6a0a8a0a6aEc6a0a8aEa0a.j0a6a7b0aEe6a7b0a.j0a8a7b"
      "0aEb6aEb6a7b0a.k0a8b0aEa6a0a6aEb0b.m0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6bEa6a0a6aEb0a.m0a6cEa"
      "6a8a6bEb0a.k0a6bEd8a6bEc0a.j0a6bEd8a6aEd0a.e" },
    { 24, 32, 0, 0,
      ".i0f.q0cCb0c.p0bCa0bCa0b.o0cCa0bCa0c.n0b8a0aCb0a8a0b.n0a8h0a.n0a8aFa2a7b2aFa8a0a.n0a8a7c8a7b8a0a.n0a8a7f8a0a.n0a8a7b8b7b8a0a.o0a8a7d8a0a.p0b8d0b.o0a6a"
      "Ef6a0a.m0a6aEi0a.l0aEj0a.k0a6aEa8a6aEe8aEb0a.j0a6aEa8a6aEe8a6aEa0a.j0a6aEa0a6aEd6a0a6aEa0a.j0a6aEa0a6bEc6a0a6aEa0a.j0a6a0a8a0a6aEc6a0a8aEa0a.j0a6a7b0a"
      "Ee6a7b0a.j0a8a7b0aEb6aEb6a7b0a.k0a8b0aEa6a0a6aEb0b.m0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6bEa6a"
      "0a6aEb0a.m0a6cEa6a8a6bEb0a.k0a6bEd8a6bEc0a.j0a6bEd8a6aEd0a.e" },
    { 24, 32, 0, 0,
      ".z.g0f.q0h.p0cCb0c.o0cCa0bCa0c.n0cCa0bCa0c.n0a8a0bCb0b8a0a.n0a8h0a.n0a8aFa2a7b2aFa8a0a.n0b7c8a7b0b.n0b7f0b.o0b8a7b8a0b.p0a6c0a6b0a.o0a6aEb0a7a0aEa6a0a"
      ".m0aEc0a7a8a7a0aEb0a.l0aEa8a6a0a7a8a7a0a8aEa0a.k0a6aEa8a0aEa7a8a7aEa0bEa0a.j0a6aEd6a8a6aEb6aEa0a.j0a6bEb6a0c6aEc0a.k0a6c0a6aEb0b6b0a.l0c6aEd0c.m0a6aEc"
      "6aEb6a0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6aEb6a0a6aEb0a.n0a6bEa6a0a6aEb0a.m0a6cEa6a8a6bEb"
      "0a.k0a6bEd8a6bEc0a.j0a6bEd8a6aEd0a.e" },
    { 24, 20, 0, 12,
      ".i0f.q0h.p0cCb0c.o0cCa0bCa0c.m0dCa0bCa0c.l0a7b8a0bCb0b8a0a.i0b6b7b0a8g0a.h0a6cEa8b0aFa2a7a8a2aFa8a0c.f0a6bEa0c8b7b8a7b8a0a6aEa0b.d0a8a6c0b8b7e8a0a6a0a"
      "7b0a.d0b6a8b6a0a8a7a8a7b8a6b0b7b0a.f0b8e6b8a6a8c0a8b0a.e0a6e8d6cEb0c.e0a6bEc6b8b6bEe0a.e0a6cEb6a0d6dEd0a.d0a6bEb6b0a.c0c6bEd0a.c0a6bEb6b0a.e0a6dEb0a.b"
      "0a6dEc0a.f0a6bEd0a.a0a6aEe0a.g0a6bEd0a.a0a6aEd0a.q" },
    { 24, 28, 0, 4,
      ".i0e.r0bCb0c.q0aCa0bCa0c.o0bCa0bCa0c.o0a8a0aCb0b8a0b.n8a0a8e0a8a0a.n8a0a2aFa7a2aFa0a8a0a.n8a0a7a8a7c0a8a0a.n8a0a7e0a8a0a.i0g7a8b7b0a8a0a.h0a8a7b8a6a0a"
      "8b7c8a0c.h0a8b0a8a0a6c8eEa6a0a.h0b.a0c6eEe0a.m0a8a6fEc0b.l0a8a6c8b6b8c0a.l0a6dEa0a7a0a8a7a8a0a.j0a8a6f0a.a0c.j0a8a6eEb6a0a.l0a8a6c0a6aEd0a.l0a8a6b0b6a"
      "Ed0a.l0a8a6c0a6bEc6a0a.l0b6bEa0a6aEd0a.m0a6b0b6bEc0a.l0a6cEa0b6bEb0a.l0a6bEb0b6bEb6a0a.q0b6bEb0a.q0a6aEd0a.q0a6aEd0a.c" },
    { 32, 22, 0, 1,
      ".l0g.x0dCa0d.w0cCa0aCa0c.v0dCa0aCa0d.u0b8a0bCa0b8a0b.u0a8a0aFb0aFb0a8a0a.b0a.a0b.i0a.a0a.c0a8aFa2aAaFa2aAaFa8a0a.b7a0a7b0a.g0a7a0a7a0a.b0a8aFa2bFa2bFa"
      "8a0a.a0a7b8a7b0a.e0a7d0b.a0a8a7aFb7aFb7a8a0b7b8c7a0a.e0a7c8a0a8a0c7b0c7a0c8a7c8a7a0a.g0a7a8b0aEa6b0a8a7a8c7a6a0aEb8c0b.i0d6aEc8b7cEb6b0d.n0c8a6h0c.t0a"
      "8b6e0c.e0b.h0c.a0a6b0a8e0a6aEb0b.b0aEb0a.f0a6c0a6bEb6a8b0aEg0bEb6aEa0a.e0a6eEf6bEh6b8b0a.e0a6a8b6aEc6h0a6bEc6a8b0a.g0a6a8b6aEa6b0a6d0d6bEa6b8b0a.h0a8c"
      "6a0b.a0d.d0b6b8b0a.j0a8b0b.l0a6b8a0a.k0c.n0c.e" },
    { 24, 25, 0, 7,
      ".f0e.r0cCa0c.p0cCa0aCa0c.o0cCa0aCa0c.n0b8a0bCa0b8a0b.m0a8a0aFb0aFb0a8a0a.m0a8aFb2aAbFb8a0a.m0a8aFb2cFb8a0a.m0a8a0aFb0aFb0a8a0a.n0dFa0e.n0b8a7a0a7b8a0b"
      ".m0a6b8a0a7b0a6a0aEa0a.l0a6d0b6bEb0a.l0a6aEa0b8b0bEb0a.l0a6aEb6eEb0a.m0a6aEa0a7cEa6a0b.m0b6b8a7a8a6a0b.n0a6a0f6a0a.n0a6d0a6bEa0a.m0a6bEc0a6aEb0a.l0a6c"
      "Eb6a0a6aEc0a.k0a6f0a6bEc0a.i0a6e0b.a0a6dEa0a.h0a6bEa0b6a.c0b6aEb.j0a6aEb6a0a.b0a6bEb0a.h" },
    { 32, 30, -8, 2,
      ".o0f.y0aCa0f.w0aCa0aCa0f.v0aCa0aCa0f.v0bCa0h.u0f8a0d.v0a8b0c8a0c.u0a7b2aFa8a0a8a0c.o0a.f0a7c8a0a8a0c.j0a.a0c7a0a.e0a7c8a0a8a0c.h0bFa0aEb7c0f8c0h.f4b7a"
      "0a7a0bFa7b8a0aEc0c7a6bEe0b.f0a.a0c8a7b8a0a6d8b6bEb6aEb6c0a.j0a7c0f8a6gEb7a6a0a.j0c.f0a8b6c8a0a6a7b8a0a.t0a6a8a6cEa0a7b0a.u0a8a6e0c.w0a6e0a.x0a6dEb6a0a"
      ".w0a6cEc6a0a.v0a6bEe6a0a.u0a6bEd6aEa0b.u0a6bEb6b0aEa0aEa0b.s0a6bEa6a0b6bEd0b.q0a6bEa6a0b6dEd0a.p0a6bEa6a0a.a0b6dEb0a.p0b6bEa0a.c0a6cEb0a.n0a6eEb0a.a0a"
      "6cEb0a.n0a6cEe0a.a0a6bEb0b.n0a6cEe0a.i" },
    { 32, 31, -8, 0,
      ".o0f.y0aCa0f.w0aCa0aCa0f.v0aCa0aCa0f.v0bCa0h.v0e8a0d.v0a8b0c8a0c.u0a7b2aFa8a0a8a0c.o0a.f0a7c8a0a8a0c.j0a.a0c7a0a.e0a7c8a0a8a0c.h0bFa0aEb7c0f8c0g.g4b7a"
      "0a7a0bFa7b8a0aEc0c7aEa6aEd0c.f0a.c0a8a7b8a0a6eEb6bEg0b.i0a7c0e8a6kEb0a.i0c.d0a8b6g0a8a7cEa0a.p0a8a6f0a.a0a8b7b0a.p0a8b6dEa0a.b0c7a0a.q0a8a6eEa0a.d0a.q"
      "0a6aEa8a6c8aEa0a.u0a6aEh0a.u0a6aEh0a.t0a6aEd0a6aEd0a.s0a6aEc0c6aEc0a.s0a6bEb6a0b6aEd0a.s0a6cEb0b6aEd0a.s0b6bEa0b6bEd0a.s0a6bEa0a.a0a6cEb0a.s0a6aEb0a.b"
      "0a6bEb0a.t6aEb0a.b0a6bEb0a.u0b.c0a6cEa0a.z.a6aEc0a.b" },
    { 32, 29, 0, 2,
      ".l0f.y0h.w0dCb0c.w0cCa0bCa0c.v0a8a0aCa0bCa0a8a0a.u0a8a0cCb0c8a0a.t0a8a0a8f0a8a0a.t0a8a0aFa2a7b2aFa0a8a0a.t0a8a0a7c8a7b0a8a0g.n0a8a0a7f0a8a0a6aEb6aEa7a"
      "0a.n0b8a7d8a0b6aEa6b0a6a8a7a0a.n0b8d0b6d0e7a0a.l0a6j0b.e0a.m0a6bEe6b0a.u0a6aEf6b0a.u0a6aEb6aEd6a0a.u0a6aEb6bEa6cEa0a.u0a6aEa0aEg0a.t0a6a0cEa6bEc0a.t0a"
      "6a7b0a6dEc0a.r0d7b0b6cEb0a.r0a6a0b8c0c6cEa0a.p0a6b0a8a7bFa0a.a0a6cEa0a.p0a6b0a7bEaFa0a.b0a6c0a.p0a6b0a7a0b7a0a.b0a6aEb0a.p0a6c0aFb0a.c0a6aEb0a.o0a6bEa"
      "0aFa0a4aFa0a.b0a6aEb0a.o0a6bEb0b4a0a.d0c.q0aEc.a0b.p" },
    { 24, 40, 0, -8,
      ".j4a0a.v4a0a.u0a7aFa0a.u0b.u0a7b0a.t0a8a7a0a.s0a7b8a0a.s0a7c0d.p0a7b0dCa0a.o0a8a7a0aCa0bCa0b.n0eCb0a8a0a.n0a6aEa0a8f0a.m0a6aEa0a2a7b2aFa8a0a.m0a6aEa0a"
      "7b8a7b8a0a.m0a6aEa0a7e8a0a.m0a6aEa0a7b8a7b8a0a.m0a6aEa0a7d8b0a.m0a6aEa0a8e0b.m0a6aEb8d0b.n0a6aEh0b.l0a6aEj0a.k0a6bEe6bEc0a.k0a6aEd6b0a6bEb0a.j0a6bEc6a"
      "0a.a0a6bEa0a.j0a6bEc6a0a.a0a8a7bEa0a.h0a6bEd8a0a.b0b7b0a.h0a6bEf0a.b0a8a7a0a.h0a6aEc6bEc0a.b0b.h0a6bEb6a0a6cEb0a.k0a6bEb0a.a0a6cEa0a.k0a6bEb0a.b0a6cEa"
      "0a.j0a6bEa6a0a.b0a6cEa0a.j0a6bEa6a0a.c0a6bEa0a.j0a6bEa0a.c0a6cEb0a.i0b6b0a.d0a6aEc0a.i0a6cEa.e0aEc0a.i0a6bEb.f0c.j0a6bEb.s0a6aEb0a.t0c.m" },
    { 24, 40, 0, -8,
      ".k4a0a.v4a0a.u0a7aFa0a.u0b.u0a7b0a.t0a8b0a.s0a8a7b8a0a.r0a7d0a.q0a7b8b7a6a0a.o0a6aEa7a0b6bEa0a.m0a6bEa0d6aEa0a.m0a6aEa0a8d0a6aEa0a.k0a6aEb0a2a7b2a0a6a"
      "Ea0a.k0a6aEb0a7b8a7a0a6aEb0a.j0a6aEb0a7d0a6bEa0a.j0a6aEa6a0a7b8a7a0a6bEa0a.j0a6aEb0a7d0a6bEa0a.j0a6aEb0a8e6aEb0a.j0a6aEc8d0a6aEb0a.j0a8a6aEc6dEa6a0a.l"
      "0a6aEe6cEa0a.l0a6bEc6dEa0a.l0a6cEa6cEa6a0a.n0a6aEa6aEa6aEa6aEa0a.n0a6bEa6aEd0a.n0a6aEa6aEe0a.n0a6bEf0a.n0a6bEf0a.n0a6bEf0a.m0a6bEc0aEc6a0a.l0a6bEc0aEc"
      "6a0a.l0a6bEb6a.a0aEc6a0a.k0a6aEb6a0a.a0a6aEb6a0a.j0a6bEb6a0a.a0a6aEb6a0a.j0a6bEb6a0a.a0a6aEc0a.j0a6bEb6a0a.b0a6aEb6a0a.i0a6d0a.c0a6d0a.h0a6cEb0a.b0a6c"
      "Eb0a.h0a6bEc0a.b0a6bEd0a.g0a6bEc0a.b0a6bEd0a.c" },
    { 32, 30, 0, 2,
      ".k0f.y0gCa.w0gCa0aCa.v0gCa0aCa.u0iCa0a.u0e8a0c8a0a.u0d8a0b8a7a0a.v0d8a0a8aFa2a7a0a.u0d8a0a8a7b0a.f0a.o0d8a0a8a7b0a.e0a7a0c.a0a.i0p8b7aEb0aFa0b.e0b6dEh"
      "6a0a8a7c0b7a0a7a4b.d0a6eEc6d8a6a8a0a8a7b8a0c.a0a.e0a6eEa6d8a0f8c0a.j0a6b0a6e8aEa0a.f0c.l0c6dEb0a.x0a6eEa0a.x0a6cEb0a.x0a6bEe0a.w0a6aEg0a.v0a6bEf0a.v0b"
      "6cEe0a.s0b6a0a6a0a6bEd0a.q0b6dEb0bEd0a.p0a6dEd0b6aEc0a.p0a6cEc0b.a0a6aEc0a.p0aEb6bEa0a.c0aEc0b.q0aEe0a.a0a6a0a6cEb0a.o0bEd0a.a0a6cEe0a.v0a6bEf0a.m" },
    { 32, 31, 0, 0,
      ".l0e.z0g.x0gCa0a.w0fCa0aCa.v0gCa0aCa.v0hCa0a.v0d8a0c8a0a.v0c8a0b8a7a0a.w0c8a0a8aFa2a7a0a.e0a.p0c8a0a8a7b0a.e0a7a0c.a0a.k0c8a0j8b7aEb0aFa0b.g0d6bEh8a7c"
      "0b7a0a7a4b.e0b6dEc6f0a7c8a0c.a0a.f0a6fEa6c8a0e8c0a.k0a6c0a6f0a6a.d0c.m0c8a6e8a0a.w0a6e8b0a.w0a6e8a0a.w0a6dEd0a.v0a6bEg0a.u0a6aEd6bEb0a.t0a6bEc0a6cEb0a"
      ".s0a6aEc0a.a0a6bEb0a.r0a6aEc6a0b6bEc0a.q0a6bEc0b6e0a.q0a6bEc6a0b6aEb0b.r0a6cEa6a0a.a0a6aEb0a.s0a6d0a.b0a6aEb0a.s0a6aEc0a.c6c0a.s0a6aEc0a.d0b.u6aEc0a.x" },
    { 24, 31, 0, 0,
      ".j0f.b0a.n0fCb0a7a0a.l0fCa0bCa7a0a.l0fCa0bCa7a0a.k0hCb0c.k0d8a0f.m0c8a0c8b0a.n0c8a0a8aFa2a7b0a.m0c8a0a8a7c0a.n0c8a0a8a7c0a.a0a.m0e8c0b7a0a.k0a6bEc0c7c"
      "0a.k0a6aEe0aEa0a7b0a.j0a6cEf0a8b0a.j0a6i0c.k0a6cEa8b0c.m0a6cEd0a.o0a8a0a6aEc0a.p0b6a0a6bEa0a.p0b6cEc0a.p0b6bEd0a.o0a6a0a6bEd0a.o0a6a0a6aEd0a.n0a6a0a6a"
      "0aEd0a.n0a6a0b6aEc0a.o0c6aEc0a.p0b6cEa0a.q0b6cEb0a.q0b6aEd0a.r0aEd0a.s0d.j" },
    { 24, 27, 0, 0,
      ".j0i.n0fCb7b0a.l0fCa0b7b0a.l0fCa0b7b0a.k0hCb0a8a0a.k0d8a0e8a0a.l0c8a0c8b0b7a0a.k0c8a0a8aFa2aEb6a7a0a.k0c8a0a7aEc6a0b.l0c8a0aEd0b.n0cEd6a0a.n0a6bEc6b0a"
      ".o0a6cEa6b0a.p0a6e0a.p0a6e8a0a.p0a8a6d0d.n0d6aEe0a.m0a6bEh0a.l0b6bEb6bEc0a.l0a6a0b6a0b6aEc0a.m0a6a0c6bEb0a.o0b6bEb6a0a.p0a6e0a.q0a6cEc0a.q0a6bEc0a.r0a"
      "Ed0a.t0c.i" },
    { 24, 31, 0, 0,
      ".j0f.q0fCb.o0fCa0b.o0fCa0bCa.m0hCb0b.l0d8a0e7b0a.k0c8a0c8b0a7b0a.k0c8a0a8aFa2a7d0a.k0c8a0a8a7c0a8b0a.k0c8a0a8a7c0a8a0a.l0f8c0b7a0a.k0a6bEb6a0aEc6a7a0a"
      ".k0a6aEg6a0b.l0a6bEc6c0a.m0a6c8b0a6b0a.n0a6d8b0a.p0a6cEc0a.p0a8a6bEc6a0a.p0a6bEd6a0a.o0a6cEd0a.p0a6cEd0a.q0a6bEc0a.r0a6aEc0a.r0a6bEb0a.r0b6aEb0a.q0a6b"
      "Eb0a.r0a6bEb0a.r0a6cEb0a.r0a6bEc0a.r0aEd0a.s0d.g" },
    { 24, 27, 0, 0,
      ".l0e.r0fCa.p0fCa0aCa.n0gCa0aCa.n0hCa0a.m0e8a0c8a0a.m0d8a0b8a7a0a.n0d8a0a8aFa2a7a0a.m0d8a0a8a7b0a.a0a.l0d8a0a8a7b0b7a0a.k0f8c0b7a0a.k0a8a6bEg0a.l0a6aEj"
      "0a.k0a6bEd6e0a.k0a6b8e0d.m0a6dEa8b.p0b6a0aEf0a.m0b6b0a6bEd0b.l0b6b0a6bEc6aEa0a.l0c6e0a6aEa0a.n0a6c0b6aEb0a.m0a6bEb6aEc0a.n0a6dEa6aEa0aEa0a.m0a6eEa6a0a"
      "Ea0a.n0a6dEa0a.a0a.p0b6bEa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".h0d.s0cCa0b.r0bCa0aCa0a.q0cCa0aCa0a.q0dCa8b.q8a0a8cFa2a.q8a0aFa2a7a8a7a.r8a0a7d.r8a0b7c.r0a8a7a0d.d0b.k0a8a7b6aEb0d8a7a0a.j0a8a7b6bEf0b.k0d6cEe0a.j0a"
      "6d0b6dEb0a.k0a6a8a0f6c0a.l0a6a8b.d0c.l0a6aEc0a.c0c.l0a6aEd0cEc0a.k0a6bEc6a0aEe0a.k0c8a6a0aEe6a0a.k0a6eEb6c0a.l0a6aEa6e0a6bEa0a.k0a6aEd6a0a6bEb0a.l0a6a"
      "Ec0b6bEb0a.m0a6aEb0a.a0a6aEa0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.t0e.sCa0e.r8a0e.r0f.r0f.r0f.r0e.m0a.e0e.l0a7a0a.d0e.l0a7a0k.l0a6aEh8a0a.k0a6bEi0a.k0a8a6dEf0a.l0d8cEd0a.o8b6cEb0a.m0a6aEh0a.l0a6aEi0a.l0a6bEa6f0a"
      ".l0a6d0f.m0a6b0bEa0a.q0a6a0a6bEd0a.m0a6a0c6cEb0a.m0a6a0b6cEc0a.n0c6bEc0a.r0a6b0b.t0b.p" },
    { 24, 27, 0, 0,
      ".q0c.s0f.q0h.o0i.n0j.n0j.m0k.m0j.n0j.j0a6aEa0a6b0g.k0a6aEa6aEb6b0cEa6a0a.j0a6aEk0a.k0a6aEj0a.j0a7a6bEh6a0a.k0a7a8aEg6a8a0a.l0a6bEe6b0a.l0a6aEi0b.k0a6b"
      "Eg0a7aEa0a.j0a6bEh0c.k0b6b.d6bEb0a.l0c.e0aEa0a.l0a6c.e6a0aEa0a.j0a6d.e6c0a.i0a6d0a.f6b0a.j0a6aEb0a.f6a0a.l0aEa0a.g0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.b0f.n0a7a0aCb0f.m0a7aCa0bCa0f.l0a7aCa0bCa0f.l0cCb0h.m0f8a0d.n0a8b0c8a0c.m0a7b2aFa8a0a8a0c.n0a7c8a0a8a0c.l0a.a0a7c8a0a8a0c.k0a7a0b8c0e.l0a7c0c7aEd"
      "0a.k0a7bEc6aEf0a.j0a8b6aEi0a.k0c6fEc0a.n0c8b6bEc0a.o0a6cEd0a.p0a6bEd0a.o0a6dEa8b0a.o0b6aEd8a0a.n0a6aEf0a.n0a6aEd6c0a.n0a6aEb6b0a6a0a.o0a6aEc6b0a6a0a.o"
      "0a6aEc6a0aEa0a.p0a6aEc0aEa0a.p0b6bEb0a.p0a6a8a6bEb0a.p0a6cEb0a.q0a6c0b.s0c.l" },
    { 24, 28, 8, 0,
      ".d0c.a0e.n0a7bCb0f.m0a7b0bCa0f.l0a7a8a0bCa0f.l0a8aEbCa0h.l6bEa8a0c8a0d.k0a7a6aEa7a8a0c8a0c.k0a7a6bEa2aFa8a0a8a0c.l0b6aEb7a8a0a8a0c.n0aEc8a0a8a0c.n0a6a"
      "Ec0d.p0a6aEf0a.p0a6bEe0a.p0a6bEd0a.p0a8a6bEc0a.q0a8a6bEc0a.m0d6cEc0a.l0a6bEc6cEb0a.l0a6aEi0a.l0a6aEb6bEe0a.l0a6aEc6a0a6aEb6a0a.m0a6aEc6a0b6a0a.o0a6bEd"
      "0a.q0a6bEc0a.p0a6cEc0a.p0a6bEc0a.q0a6aEb0b.s0c.l" },
    { 24, 31, 8, 0,
      ".g0f.qCb0f.oCa0bCa0f.nCa0bCa0f.m0bCb0h.k0a7b0e8a0d.k0a7b0a8b0c8a0c.k0a7d2aFa8a0a8a0c.k0a6aEa0a7c8a0a8a0c.k0a6aEa0a7c8a0a8a0c.k0a6aEb8c0e.l0a7a6aEb0b7a"
      "6aEc0a.l0a6aEi0a.m0a6bEg0a.n0a6fEc0a.p0a8c6aEb0a.o0a8a6cEc0a.o0a6a8b6aEc0a.n0a6cEd0a.n0a6bEe6a0a.n0a6aEd6a0b.n0a6bEb6b0a.p0a6bEb6a0a.r0a6bEb0a.r0a6bEb"
      "0a.r0a6bEb0a.r0a6cEb0a.p0a6cEc0a.p0a6bEc0a.q0a6bEa0b.s0c.o" },
    { 24, 37, 8, -7,
      ".i4a0a.v4a0a.u0aFb0a.u0b.u0a7b0a.t0a7aEa0a.t0a7aEa0d.p0a7a0bCa0d.n0a7a0bCa0aCa0c.n0a7a0a4a0aCa0e.n0cCa0f.n0a8b0a8a0e.m0a8a7a2aFa0f.m0b7c8a0e.m0a7c8b0d"
      ".n0a8a7a8a0a8a0d.k0b.b0a8a0a8a0e.j0a7b0b.a0g.k0a7aEb6a0bEc0c.l0a6aEj0a.k0a8a6bEa6aEe6a0a.l0a8b6bEd6a0a.n0c6cEb6a0a.o0a6cEb6a0a.o0a6dEb0a.o0a6bEe.p0a6a"
      "Ee0a.o0a6aEd6a0a.p0a6aEb0c.q0a6bEa6b0a.r0a6bEb6a0a.r0a6cEb0a.r0a6cEb0a.p0a6dEb0a.p0a6bEc0a.q0a6aEb0b.s0c.o" },
    { 24, 37, 0, -7,
      ".l0a4a.v0a4a.u0aFb0a.u0b.u0a7b0a.t0aEa8a0a.r0cEa8a0a.q0cFaEa7b0a.o0cCa0aEa7c0a.n0cCa0b7c0a.n0e6aEa7a0b.n0c8a0aEb0a7a8a0a.m0d6aEb0a7a0a.o0c6aEa6a7c0a.n"
      "0b6c0a8a7a8a0a.o0a6c0a8b0a.b0a.l0a6c0a7a0b.a0b7a0a.k0a6aEa6a0a6aEa0b8a0a7a0a.k0a6aEb6aEa0a.c0a7a0a.k0a6bEa6aEb.d0a.l0a6bEc6a.q0a6bEc6a.q0a6cEc.r0a6bEb"
      "6a0a.q0a6bEd0a.p0a6cEd0a.p0a6cEc0a.q0b6bEc0a.r0a6aEc0a.r0a6aEc0a.r0a6aEb6a0a.q0b6aEb0a.q0a6cEb0a.q0a6aEa6bEa0a.r0aEe0a.r0aEd0a.s0d.f" },
    { 24, 32, 0, 3,
      ".h0e.r0dCb0a.e0a.j0dCa0bCa0a.c0a7a0a.i0dCa0bCa0a.c0a7a0a.h0fCb0b.c0a7a0a.h0j.d0a.i0c8a0a8e.n0b8a0aFa2a7b2a8a.n0b8a0a7c8a7a8a.n0b8b7d0a8a.n0d8d0aEb.n0a"
      "6c8cEc.m0a6aEi.m0aEb6bEf.m0aEb6a0a6aEe0a.l0a6aEa6a0a6bEd6a0a.k0a6aEb0b6cEc6a0a.j0a6aEb0c6aEe0a.k6bEa0a.a0b6aEe0a.j6bEa0a.c0a6aEd0a.j0a6a0b.d0a6aEc0a.j"
      "0a6a7a8a0a.b0a6bEb0a.l0a7b0a.a0a6cEa6a0a.k0a7a8b7a0a6cEb0a.l0a7a8a7a0b6dEb0a.l0a7b0a.a0a6aEe0a.k0a7b0a.b0bEd0a.k0a7b0a.d0aEb0a.m0b.f0b.m0aFb0a.u0a4a.v"
      "0a4a.n" },
    { 24, 30, 8, 4,
      ".d0a.f0d.l0a7a0a.d0f.k0a7b0a.b0h.j0a7b.cCa0g.k0a7a.cCa0h.j0a6aEa.b0b8a0f.k0aEb0b8a0a8a0f.j0a6aEb0a2aFa0a8a0e.k0a6aEb0a7b0f.l0a6aEb0a8b0e.l0a6aEc6a8a0a"
      "8b0a.n0a6aEd6bEa0a.n0a6bEf0a.n0a6bEc8a6aEa0a.m0b6bEb6a8a6aEa0a.k0b6bEc6a8b6aEa0a.j0a6aEf6a0a6b0a.j0a6aEe6b0b6aEa0a.j0a6aEc6a0c.a0a6aEa0a.k0a6aEb0c.a0a"
      "8a0aEa0a.k0a6bEc0a.a0a7a0b.m0a6aEc6a0b7c0a.m0a6bEc0a7aFa7a0a.l0a6dEb0a8a0b.l0a6cEc0aEa8a0a.m0a6bEb0cEa7a0a.n0a6b0a.c0b.p0b.c0aFb0a.u4a0a.v4a0a.j" },
    { 32, 29, -8, 1,
      ".s0b.z.cCb0a.z.bCa0bCa.z.bCa0bCa.z.b0aCb0a.z.b0d.z.c0a8b.z.b0a7b2a.v0a.f0a7b.q0a.a0c7a0a.e0a7b.o0bFa0aEb7c0f8b0a7cEa0c.g4b7a0a7a0bFa8c6a8aEb0c7bEe0a.h"
      "0a.a0c8a7b8a0a6d.a0b6cEd0a.l0a7c0e.c0a8a6c8aEa0a.m0c.i0b6bEb0a.z0a6aEd0a.x0a6cEc0a.w0a6bEe0a.v0a6bEd6aEa0a.v0a6bEb6c0a.v0a6bEc6a0b.w0a6bEc0a.y0a6cEa0b"
      ".z0a6bEc0a.y0b6bEc0a.z0a6bEc0a.y0a6bEc0a.x0a6bEc0a.y0a6aEc0a.c" },
    { 32, 31, 0, 0,
      ".l0e.z0fCa.x0fCa0aCa.v0gCa0aCa.v0hCa0a.u0e8a0c8a0a.u0d8a0b8a7a0a.v0d8a0a8aFa2a7a0a.u0d8a0a8a7b0a.f0a.o0d8a0a8a7b0a.e0a7a0c.a0a.i0g8c0f8b7aEb0aFa0b.f0a"
      "6bEi6a8aEa8a7c0b7a0a7a4b.f0a6aEg6e0a8a7b8a0c.a0a.g0a6bEb8a6d0f8c0a.l0a6e8b0b.f0c.m0a6f0a.x0a6e0a.x0a6bEb6b0a.x0a6bEe0a.x0a6bEd0a.y0a6cEc0a.y0a6a0a6aEb"
      "0a.y0b6bEb0a.x0a6cEc0a.w0a6cEb6a0a.w0a6cEb6a0a.x0a6cEb0a.z0a6cEb0a.z0aEd0a.z.b0aEb0a.z.c0b.u" },
    { 24, 32, 0, 0,
      ".l0d.s0f.q0h.p0h.p0h.o0j.n0j.n0j.n0j.n0j.n0j.o0h.p0a6aEe6a0a.n0a6aEg0a.n0a6bEg0a.m0a8a6aEd8aEb0a.m0a6bEd8a6bEa0a.m0a6bEc6cEa0a.m0a6bEc0a6bEa0a.m0a6aEe"
      "0a6aEa0a.l0a6bEe0a6b0a.l0a6aEf0c.m0a6aEc6aEc0a.n0a6aEb6cEb0a.n0a6bEa6a0a6c0a.n0a6bEb0a6c0a.o0a6aEc6c0a.o0a6bEb6aEb0a.o0a6cEa0a.q0a6cEb0a.q0a6bEd0a.p0a"
      "6b0d.h" },
    { 24, 32, 0, 0,
      ".l0d.s0f.q0h.p0h.p0h.o0j.n0j.n0j.n0j.n0j.n0j.o0h.o0a6bEa6aEa6aEa0a.o0aEa6bEa6aEa6b0a.m0aEb6cEa6c0a.m0aEb8a6cEa6a8a0a.l0a8aEa6a0a6e0b.l0a6c0a6e0a.m0a6b"
      "8a0a6e0b.l0aEa6a0a6bEc6a0a6a0a.k0a6b0a6aEe6aEa0a.l0c6bEd6aEa0a.m0a6cEd6a0a.n0a6eEb6a0a.n0a6c0a6bEa6a0a.n0a6c0a6bEa6a0a.n0a6eEb0a.o0a6aEb6aEc0a.r0a6aEb"
      "6a0a.r0a6aEb6b0a.p0a6aEd6a0a.q0dEb0a.e" },
    { 24, 32, 0, 0,
      ".l0d.s0f.q0h.p0h.p0h.o0j.n0j.n0j.n0j.n0j.n0j.o0h.p0a8a6e8a0a.n0a8a6a8a6e0a.n0a6a8a6a8a6e0a.m0a8a6a8a6c8a6aEa0a.m0b8a6a8a6b0a8a6aEa0a.m0a8b6a8a6a0a6a8a"
      "6a0a.m0a6b8a6a8a0a8a6aEa0a.m0a6aEa6aEa6b0a6b0a.l0a6aEa6aEc6a0a7b0a.l0a6bEa6aEa6b0c.m0a6cEa6b0a6a0a.n0a6bEa6b0a6a0b.n0a6d0a6a0a6a0a.n0a6d0b6a0b.o0a6aEa"
      "6e0a.o0a6bEa6bEb0a.o0a6d0a.q0a6cEb0a.q0a6bEd0a.p0a6b0d.h" },
    { 24, 32, 0, 0,
      ".l0d.s0f.q0h.p0h.p0h.o0j.n0j.n0j.n0j.n0j.n0j.o0h.o0a8a6a8a6a8a6a8a0a.o0a6a8a6a8a6a8c0a.m0a6a8a6a8a6a8a6a8b0a.m0a8a6a8a6a8a6a8c0a.l0a8a6a8a0a8a6a8c0b.l"
      "0a6a8a6a0a6a8d0a.m0a8a6a8a0a8d6a0b.l0a6b0c6a0a6a0b7a0a.k0a7b0b6a0a6a0a6a0a7a0a.l0c6a0a6a0a6a0a6a0a.n0a6a0a6a0a6a0a6b0a.n0f6c0a.n0a6a0a6a0a6a0a6b0a.n0f"
      "6c0a.n0a6a0a6e0a.o0a8b6d0b.r0b6a0a6a0a.r0a6a0a6c0a.p0a8d6b0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".l0d.s0f.q0h.p0h.p0h.o0j.n0j.n0j.n0j.n0j.n0j.o0h.p0b8f0a.n0b8a0a8e0a.n0a8a0a8a0a8e0a.m0b8a0a8a0a8d0a.m0c8a0a8b0a8c0a.m0a8a0a8a0a8a0a8b6a0a.m0a6a8a0a8b"
      "0a8a6a8a0a.m0b6a0a6a0c8a6a0a.l0b6a0a6a0d7a8a0a.l0a6a0i.m0b6a0a6a0e.n0c6a0f.n0b6a0a6a0a6a0c.n0a6a0h.o0a6a0a6b0d.o0b6a0a6a0d.o0c6a0b.q0c6a0a6a0a.q0b6a0a"
      "8a0a8a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.n7b0a.m8a7b0a.j0c7b0a.j7b0e.i8a7b0cCa0b.g0a7b0aCb0d.f0a6aEa0g.f0a6aEa0a8a0e.f0a6aEa0g.f0a6aEa0g.f0a6aEa0f.g0a6aEa0e.h0a6aEa0d.i0a8aEa6a0d.i0a6aEb"
      "6c0a.h0a6aEe0a.h0a6bEd0a.h0a6cEc0a.h0a6cEc0a.i0a6bEc0a.i0a6bEd0a.h0a6bEd0a.h0a6bEd0a.h0a6bEb0aEa0b.g0a6cEa0aEc0a.f0a6cEa0a6aEb0a.f0a6cEa0a6bEa0a.g0a6b"
      "Eb0a6a0a.h0a6cEb0a.j0a6bEb0a.k0a6bEb0a.j0a6aEc0a.i0a6bEb0a.i0a6bEb0a.k0a6b0a.m0b.e" },
    { 16, 37, 0, 0,
      ".l0d.k0a7c0a.k0a7b0a.l0b8a.f0e.a0a7b0a.e0cCa0c7c0a.d0eCb0a7a0b.e0h6a0a.f0f8a0a6a0b.e0h6aEa0a.f0g6aEa0a.f0g6b0a.g0e6c0a.h0d6c0a.h0c6c8a0a.h0a8c6c0a.h0a"
      "8b6d0a.h0a8b6d0a.h0a8b6d0a.i0a8a6bEb.i0a8b6cEa0a.h0a8a6cEb0a.f0c8a6cEb0a.d0b6b0a8a6bEc0a.c0a6bEa6b0a6bEb6a0a.c0aEc6aEa0a6bEb6a0a.c0aEb6b0b6aEb6a0a.d0a"
      "Eb6a0c6aEb6a0a.e0c.a0a6bEa6a0a.j0a6aEb6a0a.i0a6bEa6a0a.i0a6e0a.i0a6e0a.j0aEa6bEb0a.j0aEd0a.k0aEb0a.m0b.g" },
    { 24, 18, 0, 0,
      ".a0f.a0d.l0a8a7d0g.k0a7c8a0i.k0b7a0cCb0g.m7b0aCa0f6a0a.l8a7b0gEa0a.l0a7b8a0eEb0a.l0a6aEa0a8a0dEa6aEa0a.k0a6aEb8a0cEa6bEa0a.l0a6aEa0b6aEa6bEb0a.l0a6aEb"
      "6aEd0f.i0a6bEf0bEd0a.i0a6aEa0a6aEa6aEg0a.j0b6cEa6aEc6bEa0a.k0a6bEe6d0a.l0a6bEc6a0d.n0a6c0b.s0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0a6aEj0a.k0f6dEc0a.i0b6dEa0a6dEb0a.h0f6bEa0b6bEb0a.g0h6bEa0e.h0i6b0a.k0j6bEa0a.j0cCa0g6aEa0b.h0a7a0aCa0aCa0e6bEa6b0a.g0a7b0bCa0e6aEe0a.g0b7a0f6a"
      "Ec6aEb0a.i0a.a0eEb6cEb0a.k8a7bEc6a0a6cEa0a.k0b7b6b0a.a0a6aEa0a.n0d.c0b.h" },
    { 24, 21, 0, 3,
      ".o0d.s0f.p0i.n0b8a0aCb0d.m0b8a0bCa0aCa0c.l0b8a7a8a0aCb0d.j0bEa0a8a2a7a8a0f.i6bEa6b8a6a7c8a0a8a0b.h0a6aEb6a8a6a8b7a2aFa7a0c.g0a8a7aEa6a0b8a6a8a6c0c.h0a"
      "7c0d8c6aEc6a0a.g0a7b0a.a0b6b8a6a8a6aEc0a.h0b.c0a6b0a8a6a0a6aEb0a.m0a6c0c6aEb0a.n0c.b0a6aEb0a.s0a6aEb0a.s0a6aEb0a.s0a7b0a.s0a7c0a.t0a7b0a.u0b.e" },
    { 16, 27, 0, 5,
      ".e0d.k0bCb0b.i0bCa0bCa0b.h0bCa0bCa0b.h8a0bCb0b8a.g8a0a8f0a8a.f8a0aFa2a7b2aFa0a8a.f8a0a7c8a7b0a8a.f8a0a7f0a8a.f8a0a7b8b7b0a8a.f0b8a7d8a0b.e0a6b0a8d0aEb"
      "0a.c0a6aEk0a.b0a6aEa6aEa0aEd6aEc0a.a0a6a0aEa0a6bEc0a6aEb0a.a0b6a0c8bEa6a0b6aEb0a.a0a8a7c0a6a8a6a0a.a0a6aEa0a.a0a7c0a6a8c0b7b8a0a.b0c6aEa0a6b0a.a0a7a8a"
      "0a.b0a6aEc0a6b0a.b0b.c0a6aEc0a6b0a.g0a6aEc0c.h0a6bEb0a.j0a6d0a.i0aEc6aEa0a.i0aEd0a.k0d.j" },
    { 24, 18, 0, 6,
      ".h0c.b0i.i0fEf7c0a.g0g8a6d7c8a0a.g0eCc8a0c7a0c.h0eCa0aCa0b.b0a.k0fCa8a0b.n0d8a0b7b0a.n0d8a0a7c0a.o0d8a0a7a0a.p0e8a0b.p0a6a0b7a0a7a0a.m0a.a0a8a6c7a8a0a"
      ".m0a6a0b8a6bEb8a0a.l0a6c0a6b0b8a0a.m0a6aEa6b0a6aEb0b.n0aEb6a0a6bEb0a.p0b6aEc0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a6cEa0d.o0e6bEb0a.l0f6a0dEa0a.j0jEb0b.i0lEa0b.i0lEa0b.i0l7b0a.h0b6a0j7b0a.g0a6a0a6a0fCb0a8a0a8a0a.f0a6b0a6c0dCa0c.a0b.f0a6b0a6aEa6d0aCa0a.k0aEa"
      "6a0a6aEb0e.l0aEc6aEd7a8a0a.m0aEb0a6b0a8a0b.o0h.i" },
    { 24, 21, 0, 3,
      ".e0d.s0f.q0i.o0dCb0a8a0b.n0cCa0aCa0b8a0b.m0dCb0a8a7a8a0b.l0f8a7a2a8a0aEa0b.j0b8a0a8a7c6a8a6bEc.i0c7aFa2a7a8b6a8a6aEc0a.i0c6c8a6a8a0b6aEa7a8a0a.g0a6bEb"
      "6a8c0d7c0a.g0a6aEb6a8a6a8a6b0b.a0a7b0a.g0a6aEb0a6a8a0a6b0a.c0b.h0a6aEb0c6c0a.m0a6aEb0a.b0c.n0a6aEb0a.s0a6aEb0a.t0a7b0a.t0a7c0a.s0a7b0a.u0b.q" },
    { 16, 27, 0, 5,
      ".g0d.k0bCb0b.i0bCa0bCa0b.h0bCa0bCa0b.h8a0bCb0b8a.g8a0a8f0a8a.f8a0aFa2a7b2aFa0a8a.f8a0a7b8a7c0a8a.f8a0a7f0a8a.f8a0a7b8b7b0a8a.f0b8a7d8a0b.e0a6b0a8d0a6a"
      "Ea0a.c0a6bEj0a.a0a6bEa6bEc0a6bEb0a.a0a6aEa6a0a6aEb6b0a6a0aEa0b6aEb0b6aEa8b0c6a0c6b0a.a0a6a8a6a0a7c8a0a.a0a8a7b0b8c6a0a7c0a.a0a8a7a0a.a0a6b0a6b0c.c0b.b"
      "0a6b0a6aEc0a.g0a6b0a6aEc0a.h0c6aEc0a.j0a6aEc0a.j0a6d0a.j0a6bEc0a.j0a6bEb0a.k0d.b" },
    { 24, 29, 0, 3,
      ".k0f.q0fCb.o0fCa0bCa.n0fCa0bCa.m0hCb0c.k0d8a0f8a0a.k0c8a0c8b0a7b0a.k0c8a0a8aFa2a7a6a0b.l0c8a0a8a7b6aEb0b.l0b8a0a8a6aEc7a0b.k0cEe6a0b7a0a.k0a6aEb8a6b0b"
      ".a0a7a0a.k0a6c8b0a.c0a7a0a.k0a6dEb0a.b0a7a0a.k0a6bEc0a.c0a7a0a.k0a6b0f.a0a7a0a.l0b6aEe0b7a0a.l0a6a0b6bEc0a7a0a.m0a6b0aEd0a7a0a.n0c6aEc0a7a0a.p0a6aEc0a"
      "7a0a.p0a6bEb0a7a0a.p0a6bEb0a7a0a.p0a6eEa0a.q0a6aEd0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".j0f.q0fCb.o0fCa0bCa.n0fCa0bCa.m0hCb0d.j0d8a0e.a0c.j0c8a0c8b0a.a7b0a.j0c8a0a8aFa2a7a6aEa0b7a.j0c8a0a8a7b6aEb0c.j0c8a0a8a6aEc6b0b.k0dEc6b0b7a0a.l8a6aEb"
      "6a8a0b.a0a7a0a.l0a6d0b.b0a7a0a.l0a8a6b8a6a0d7a0a.l0a8a6b8bEc0a7a0a.l0a8a6bEb6aEc0b.m0a6bEa6cEb0b.m0a6d0a6aEb0b.n0a6b0a6aEb6a7a0a.o0c6aEa6a0a7a0a.p0a6b"
      "Eb0a7a0a.p0a6cEc0a.p0a6aEe0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".g0f.qCb0f.oCa0bCa0f.nCa0bCa0f.l0cCb0h.k0a8a0f8a0d.k0a7b0a8b0c8a0c.k7a0b6a7a2aFa8a0a8a0c.k0cEc7a8a0a8a0c.k0b6cEc0a8a0c.k0a7a0b6cEc0b.l0a7a0a.a0b6b8aEc"
      "0a.k0a7a0a.c0a8b6aEb0a.k0a7a0a.b0a6dEb0a.k0a7a0a.c0a6bEc0a.k0a7a0a.a0b6cEb6a0a.k0a7a0b6cEd0a.l0a7a0a6bEf0a.l0a7a0a6aEc6aEb0a.m0a7a0a6aEb6a0c.n0a7a0a6a"
      "Eb6a0a.p0a7a0a6bEa6a0a.p0a7a0a6bEa6a0a.p0a6dEb0a.p0a6aEd0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".h0f.qCb0f.oCa0bCa0f.nCa0bCa0f.k0dCb0h.j0a8a0g8a0d.j0a7b0b8b0c8a0c.j7a0bEb7a2aFa8a0a8a0c.j0c6aEc7a8a0a8a0c.j0b6cEc6a0a8a0c.j0a7a0b6cEb0d.k0a7a0a.a0b8a"
      "6aEc6a.l0a7a0a.b0b6aEc0a.l0a7a0d6a8a6aEb0a.l0a7a0a6aEb8b6aEb0a.l0b6aEh0a.l0b6aEb6bEc0a.m0b6aEb0a6aEc0a.m0a7a6aEb6a0a6b0a.n0a7a0a6aEb0c.o0a7a0a6a8aEb0a"
      ".p0a6dEb0a.p0a6aEe0a.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".k0e.r0g.p0aCa0g.o0aCa0g.o0aCa0h.n0c8a0f.n0d8a0e.n0a7a8a0a8a0e.c0b.i0a7a8a0a8a0e.b0a7b.i0a8b0a8a0fEb8a7a.h0j6aEb0a8b.c0eEk6a0a.a0b.b0aEo8a0a.e0a7b6gEg"
      "0a.f0a7a8a0e8a6bEe0a.h0b.e0a6bEe0a.o0a6cEc0a.p0a8b6aEb6a0a.p0a6bEd0a.o0a6cEd0a.n0a6bEe6aEa0a.l0a6bEd6a0bEa0a.l0a6aEd6a0a6aEb0a.k0a6bEc6a0a6bEb0b.j0a6a"
      "Ec6a0c6b0aEb0a.h0a6bEc0a.c0c6bEb0a.e0b6bEb6a0a.d0a6dEb0a.c0a6eEa6a0a.c0a6cEd0a.b0a6cEe0a.c0a6bEc0b.c0a6bEf0a.m" },
    { 24, 30, 0, 2,
      ".e0f.qCa0g.oCa0aCa0g.nCa0aCa0g.n0aCa0i.m0a8a0c8a0e.n0a7a8a0b8a0d.m0a7a2aFa8a0a8a0d.n0a7b8a0a8a0d.n0a7b8a0a8a0d.n0a8c0f.o0c6aEd0a.p0a6aEe0a.q0a6aEb6a0a"
      "Ea0a.m0dEc6a0aEa0a.l0a7cEc6a0aEb0a.l0a8b7a8a6b0a6bEb0a.l0f6cEa0b.p0b6aEd0a.o0a6bEf0a.m0a6bEd6a0aEa0a.m0a6aEc6c0aEa0a.l0a6bEc0c6aEb0a.k0a6aEc6a0b6bEa0a"
      "Ea0a.i0b6aEc0a.a0a6dEb0c.f0a6bEb6a0a.b0eEd0a.d0b6bEb6a0a.d0a6cEc0a.c0a6eEa6a0a.c0a6bEd0b.b0a6fEb0a.c0a6bEc0b.c0a6cEe0a.m" },
    { 32, 28, -8, 4,
      ".j0f.yCb0f.x0bCa0f.vCa0bCa0f.v0aCb0h.u0f8a0d.v0a8b0c8a0c.u0a7b2aFa8a0a8a0c.v0a7c8a0a8a0c.v0a7c8a0a8a0c.q0f8c0i.k0cEf0c7a6aEa6aEe0a.i0a7c0b6gEb6aEg0a.h"
      "0a7a8b7a0g6e0c6aEc0a.h0d.g0b6f0a6aEb0a.u0a6f0a6aEa0a.v0b6c0a7b8a0a.v0aEd0a8a7b0a.u0a6aEe0b7a0a.t0a6aEe6aEa0b.t0a6bEc6b0aEa0aEa0b.r0a6bEc0b6bEd0b.p0a6b"
      "Eb6a0b6dEd0a.o0a6bEb6a0a.a0d6bEb0a.o0a6bEb6a0a.c0a6cEb0a.n0a6dEa0aEa0a.a0a6cEb0a.n0a6cEe0a.b0a6bEa0a.o0a6bEf0a.l" },
    { 24, 30, 0, 2,
      ".i0f.q0fCb.o0fCa0bCa.n0fCa0bCa.m0hCb0a.m0d8a0f.h0b.c0c8a0c8b0a.h0a7b0a.b0c8a0a8aFa2a7b0a.g0a7b0a.b0c8a0a8a7c0a.h0a8b0a.b0c8a0a8a7c0a.h0a6a0j8c0b.h0a6a"
      "Eb6bEc6dEb6a0e.d0a6aEr0a.d0a6eEg6d8a7b0a.d0c6cEe8a0e8a7a0a.g0a6bEe0a.e0b.i0a6bEd0a.p0b6bEc0a.p0a6bEd0a.p0a6cEc6a0a.n0a6dEe0a.m0a6a0b6bEe0a.l0a6c0a6cEc"
      "0a.i0e6aEb0a6cEc0a.g0a6eEb0c6cEb0b.f0a6cEc0a.c0a6bEc0a.f0a6dEa0a.d0a6bEc0a.g0aEa6bEb0a.b0a6eEb0a.g0aEd0a.b0a6bEf0a.n0a6bEf0a.a" },
    { 24, 30, 0, 2,
      ".n0e.r0fCa.p0fCa0aCa.n0gCa0aCa.n0hCa0a.m0i8a0a.m0g8a7a0a.n0f8aFa2a7a0a.m0c7c0a7b0a.n0b6a8a7b0a7b0a.n0a6bEa8a0a8c0a.m0a6bEb0a6a0c.m0a6cEa0aEb0a.o0a6bEb"
      "0aEb0b.n0a6bEb0aEa0a7b0a.m0b6b0aEb0a8a7a0a.n0dEb0c.n0a6cEc0a.p0a6a0a6aEd0a.o0a6cEe0a.m0a6b0a6aEe0a.m0a6b0a6bEe0a.k0a6d0a6bEd0a.h0d6cEb0a6bEc0a.g0a6fEb"
      "0c6bEb0b.f0a6eEa0b.b0a6bEc0a.f0a6cEb0a.d0a6bEc0a.g0aEa6bEb0a.b0a6eEb0a.g0aEd0a.b0a6bEf0a.n0a6bEf0a.b" },
    { 32, 27, 0, 5,
      ".p0f.y0h.w0hCa0a.v0hCa0a.u0iCa0a.u0g8a0c.u0f8a0d.u0f8a0a8a7a0a.u0f8a0a8a7a0a.q0j8a0a8b0a.o0bEb6aEa6cEe6b0c.l0aEc6a8a6cEk0e.g0a6c8a6cEc6hEc8a7b0a.g0d6g"
      "0f6c0a8a7b0a.j0a6f8a0a.e0e8a7a0a.i0a6f8a0a.k0b.j0a6dEc0a.v0b6dEd0a.u0a6b0a6cEd0a.q0c6d0b6bEd0a.n0b6fEb0a6cEc0a.m0a6f0aEb0a.a0a6bEc0a.m0a6dEb.a0b.b0a6b"
      "Eb0a.n0a6cEb0a.d0b6aEc0a.o0aEa6aEc0a.b0a6eEb0a.o0aEd0a.b0a6bEf0a.v0a6bEf0a.j" },
    { 24, 32, 0, 0,
      ".j0f.qCa0g.oCa0aCa0g.nCa0aCa0g.b0b.j0aCa0j7b0a.i0a8a0c8a0f7b0a.j0a7a8a0b8a0e8b0a.i0a7a2aFa8a0a8a0d.a0aEa0a.j0a7b8a0a8a0e6aEa0a.j0a7b8a0a8a0d6aEa0a.k0a"
      "8c0d6a0aEb0a.l0cEa6d0aEa0a.m0a6cEd0b.n0a6b8a6aEc0a.n0a6b8a0a8aEb0a.n0b6a0b6bEb0a.m0a8cEe6a0a.m0a8a7b0g.n0cEf0a.m0a6bEh0a.k0a6bEc6bEd0a.k0a6bEc0a6aEd0a"
      ".k0a6bEb0b6bEd0a.j0a6bEb0a.a0a6aEd0a.j0a6cEa0a.a0a6bEc0b.j0a6bEb0a.a0a6aEe0a.i0a6cEb0a.a0a6aEe0a.i0a6bEb0a.a0a6cEc0a.i0a6aEc0a.b0a6cEb0a.j6aEb0a.c0a6c"
      "Eb0a.k0b.d0a6aEd0a.r6aEc0a.b" },
    { 24, 31, 0, 1,
      ".g0f.qCb0f.oCa0bCa0f.nCa0bCa0f.n0aCb0h.m0f8a0d.n0a8b0c8a0c.m0a7b2aFa8a0a8a0c.n0a7c8a0a8a0c.n0a7c8a0a8a0c.n0a8c0g.k0d8a7a8b6bEb6a0c.f0bEd0a6cEg6a0c.b0a"
      "Ea6e0a8a6aEh7c8a0b8a7a0f8a6aEd6a0c8b7b0b7b0a.e0a8a6aEb6b8a0a.a0b7b0b8a0b.e0a8a6aEb6a0b.d0b.b0b.f0a8a6aEd6a0a.o0a8a6bEe0b.m0a6aEg0a.m0a6bEc6aEd0a.l0a6a"
      "Ec6cEc0a.k0a6aEc6a0a6cEc0c.h0a6aEb6a0a.a0a6dEd0a.g0a6aEb6a0a.b0a6eEb0a.g0a6bEa6a0a.c0b6cEb0a.h0a6cEa0a.d0a6bEb0a.h0a6cEa0a.d0a6bEb0a.h0a6cEa0a.d0a6aEb"
      "0a.i0a6cEa0a.e0c.j0a6bEa0a.k" },
    { 24, 32, 0, 0,
      ".h0g.p0gCa0a.n0gCa0aCa0a.g0c.c0gCa0aCa0a.g8a7b0a.a0iCa0b.g7c0a.a0e8a0f.g8a7a0a7a0e8a0c8b0a.h0bEa0a.a0d8a0a8aFa2a7b0a.g6bEa0a.a0d8a0a8a7c0g.b0a6aEa0a.a"
      "0d8a0a8a7c0aEd7b0a.a0a6aEb0h8c0a6c7a8a7b0a.a0a6aEb6a0e8a7a8a6a0g7a0a.a0a6bEe6bEb6b0a.f0a.c0a6bEe6dEa0a.k0b6cEg0a.m0b6bEf0a.n0b6cEd0a.o0a8a6bEc6a0a.o0a"
      "6cEe0a.m0a6cEg0a.l0a6bEh0a.l0a6bEc6bEd0a.j0a6bEc6a0a6bEc0a.j0a6aEd6a0b6aEc0a.i0b6aEc6a0a.a0a6bEa6a0a.h0a6cEb6a0a.a0a6d0a.h0a6cEc0a.a0a6e0a.h0a6bEc6a0a"
      ".a0a6bEb0a.i0a6bEc0a.b0aEa6aEc0a.i6cEb0a.c0aEa6aEb0a.i0aEa6aEb0a.d0aEc0a.j6aEc.f0c.g" },
    { 32, 30, 0, 2,
      ".o0eCa.x0fCa0aCa.v0gCa0aCa.v0hCa0a.v0d8a0c8a0a.u0d8a0b8a7a0a.v0d8a0a8aFa2a7a0a.u0d8a0a8a7b0a.s0g8a0a8a7b0a.r0a6c0f8c0a.q0a6c8a6b0dEa0l.i0a6a8a6bEm0a7d"
      "0a.i0b6bEa8a6cEf0c8a7b0a.j0a8a6bEb8a0c6f0e.k0a6cEc6a0a.a0f.o0a6cEc6aEb0a.s0b6bEi0a.p0b6cEd6a0a6bEc0a.n0a6cEd6a0c6cEb0a.m0a6cEc6a0b.c0a6cEb0a.l0a6cEa6b"
      "0a.f0a6cEa0a.l0a6cEa0b.h0a6bEb0a.k0a6bEb0a.j0a6aEb0a.k0aEd0a.i0a6cEa0a.l0d.j0a6cEa0a.z.a0aEa6aEb0a.z0a6aEc0a.z.a0a6aEb0a.z.b0c.z.p" },
    { 24, 34, 0, 0,
      ".f0b.c0e.m0a8a7a0a.a0g.l0a7a0a.a0i.k0a7b0eCb0c.k0a8a7a0dCa0bCa0c.j0gCa0bCa0c.j0a6aEa0b8a0bCb0b8a0a.j0a6aEa0a8a0a8f0a8a.j0a6aEa0a8a0aFa2a7b2aFa0a8a.k0a"
      "6aEa8a0a7c8a7b0a8a.k0a6aEa8a0a7f0a8a.k0a6b0b8a7d8a0a.m0a6aEb0a8d0b.m0a6bEh0b.l0a6aEj0a.k0a6bEe6bEc0a.j0a6bEd6b0a6bEb0a.i0a6bEd6a0a.a0a8a6aEa0a.i0a6bEd"
      "6a0a.a0a8a7bEa0a.h0a6bEd8a0a.b0b7b0a.h0a6aEg0a.b0a8a7a0a.h0a6aEc6bEc0a.b0b.h0a6aEc6a0a6aEd0a.k0a6aEc0a.a0a6aEc0a.k0a6aEc0a.b0a6aEc0a.j0a6aEb6a0a.b0a6a"
      "Ec0a.j0a6aEb6a0a.b0b6aEb0a.j0a6aEb0a.c0a6bEb6a0a.i0a6bEa0b.c0aEd0a.j0a6aEb0a.d0aEc0a.i0a6bEb0a.e0c.j0a6bEb0a.r0a6aEb0a.t0c.m" },
    { 32, 29, 0, 2,
      ".l0f.y0h.w0dCb0d.v0cCa0bCa0c.v0cCa0bCa0c.u0b8a0bCb0b8a0b.t0a8a0a8f0a8a0a.t0a8a0aFa2a7b2aFa0a8a0a.t0a8a0a7c8a7b0a8a0g.n0a8a0a7f0a8a0aEc6aEa7a0a.n0b8a7d"
      "8a0bEb6b0a8b7a0a.n0b8d0c6c0e7a0a.l0a6j0b.e0a.m0a6aEd6d0a.u0a6aEe6c0a.u0a6aEb6aEc6b0a.u0a6aEb6bEa8b6aEa0a.t0a6aEa6a0aEf6a0a.t0a6aEa0aEb6aEc6a0a.t0a6a0b"
      "6dEc6a0a.r0a6a0a7b0c6bEc0a.r0a6a0a8a7a8a0a.a0b6bEb0a.q0a6a0a8a0a.d0a6cEb0a.p0a6aEa0b.e0b6bEa0a.p0a6aEb0a.e0a6bEb0a.p0a6bEa0a.e0a6bEb0a.o0a6cEa0a.e0a6a"
      "Eb0a.p0a6bEb0a.f0c.r0a6aEb.r" },
    { 24, 32, 8, 0,
      ".i0f.qCa0g.oCa0aCa0g.c0c.hCa0aCa0g.b0a7b0b.g0aCa0i.a0a7c0a.g0a8a0c8a0e.a0a8b7a0a.h0a7a8a0b8a0d.a0a6aEa0b.g0a7a2aFa8a0a8a0d.a0a6aEa0a.d0a.d0a7b8a0a8a0e"
      "6aEb0a.c0a7a0b.b0a7b8a0a8a0eEb0a.d0a7b8a0a.a0a8c0e6aEb0a.e0a7c0d6bEg6a0a.e0a8b0a7a6aEk0a.g0a8b6aEj0b.i0a6fEe0a.l0c8c6aEc0a.o8a6dEc0a.n0a6a8b6aEc0a.n0a"
      "6bEd6a0a.n0a6bEe6a0a.n0a6aEd6a0b.n0a6bEc6a0a.p0a6bEb6a0a.r0a6aEc0a.r0a6bEb0a.r0a6bEb0a.r0b6bEb0a.p0a6dEb0a.p0a6bEc0a.q0a6c0b.s0c.z.o" },
    { 24, 31, 0, 1,
      ".l0a.vCa0a.uCa0aCa.f0a.nCa0aCa.f0a.n0aCa0a.f0b.m0a8a0a.f0b.n0a7a.f0b.m0a7a2a.f0b.n0a7a.f0b.m0b7a.a0d.a0b.f0i8a0a7bEb0c.e0a8a7b8a6a8aEb0c7aEf0a.c0a8a7c"
      "0a6f0b6cEd0a.c0c7a0g.b0a8b6b8aEa0a.f0a.j0b6bEb0a.r0a6aEd0a.p0a6cEc0a.o0a6aEf0a.n0a6bEe6a0a.n0a6aEc6c0a.n0a6bEc6a0b.o0a6bEb6a0a.q0a6bEb0b.r0a6bEb6a0a.r"
      "0a6bEc0a.r0a6bEc0a.q0a6bEc0a.p0a6bEc0a.q0a6d0a.s0d.z.b" },
    { 32, 32, -8, 0,
      ".z.w0f.y0fCb.w0fCa0bCa.v0fCa0bCa.o0b.d0hCb0a.b0a.k0a7b0a.c0d8a0f.a0a7a0a.j0a7b0a.c0c8a0c8b0a.b0a7a0a.j0a7b0a.c0c8a0a8aFa2a7b0a.a0a7a0a.j0a8a7a0a.c0c8a"
      "0a8a7c0a.c0a.l0a8aEa0a.b0c8a0a8a7c0a.p0a6aEb0a.b0e8c0a.q0a6aEb0c8b6b0c.s0a6aEe6bEa6c0a.s0a6aEk.t0b6dEf.v0d6aEe0a.w0a6bEf0a.w0a6bEe0a.w0a6dEc0a.w0b6cEd"
      "0a.w0c6bEc0a.y0b6aEd0a.z0a6aEc0a.z0a6aEc0a.z0a6aEb6a0a.y0a6bEb0a.y0a6cEb0a.y0a6dEa0a.z0aEa6bEb0a.z0aEd0a.z.a0d.e" },
    { 32, 32, 8, 0,
      ".j0f.y0gCa.w0gCa0aCa.v0gCa0aCa.u0iCa0a.u0e8a0c8a0a.u0d8a0b8a7a0a.v0d8a0a8aFa2a7a0a.u0d8a0a8a7b0a.v0d8a0a8a7b0a.u0b6a0d8c0k.j0a6bEl8a6a0a7d0a.i0a6aEk6b"
      "0c8a7b0a.i0a6bEb8a6h0h.j0a6bEb6a8b0g.p0a6bEc6c0a.v0a6bEd6a0a.w0a8a6aEc6a0a.x0b6bEb6a0a.x0b6bEc6a0a.x0b6bEd0a.w0a6a0a6bEd0a.v0b6a0a6bEc0a.v0a6a0a6a0a6a"
      "Ec0a.v0a6a0b6bEb0a.x0b6bEb0a.y0a6cEa0a.z0a6cEb0a.z0aEa6bEb0a.z0aEd0a.z.a0d.z.z" },
    { 24, 32, 0, 0,
      ".j0e.r0g.k0b.c0fCa0a.j0a7b0a.a0fCa0aCa0a.h0a7c0hCa0aCa0a.b0a.e0a8a7a0a.a0e8a0bCa0b.a0a7a0a.e0h8a0b8b0a.b0a7a0a.e0a6aEa0d8a0a8aFa2a8a.c0a7a0a.f6bEa0c8a"
      "0a7d0a.c0a.g0a6aEa0d8a7c0a.l0a6aEb0d8c0a.m0a6aEb8b6b0c.n0a6aEb6bEa6c0a.m0a6aEi0a.m0a6cEf0a.n0c6aEe0a.o0a6bEf0a.o0a6bEe0a.o0a6dEc0a.p0a6cEd0a.p0a6cEc0a"
      ".q0b6bEc0a.r0a6aEc0a.r0a6aEc0a.r0a6aEc0a.q0b6aEb0a.q0a6cEb0a.q0a6dEa0a.r0aEa6bEb0a.r0aEd0a.s0d.z.c" },
    { 24, 29, 0, 3,
      ".i0e.r0g.d0a.k0gCa.c0a7a0a.i0gCa0aCa.b0a7a0a.i0gCa0aCa.b0a7a0a.h0e8a0cCa0a.c0a.i0d8a0b8b0a.n0c8a0a8aFa2a8a.o0c8a0a7d0a.o0c8a7c0b.p0c8c0bEa.n0a6c0d6aEa"
      ".m0a6aEd6cEb.m0aEb6bEg0a.k0a6aEa6a0a6bEe0a.k0a6aEb0b6bEe0a.j0a6aEb0b6dEd0a.i0a6aEb0c6a0a6bEc0a.j0a6aEa0a.a0b6b0a6aEc0a.i0a6aEa0a.b0c6bEc0a.i0a6a0b.d0a"
      "6aEc0a.j0a8a7b0a.b0a6bEb0a.l0a7b0a.a0b6aEc0a.l0a8a7a0b6cEb0a.m0a8a0a.a0a6cEb0a.n0a.c0aEa6aEc0a.r0aEd0a.s0d.z.d" },
    { 24, 32, 8, 0,
      ".i0f.q0h.o0aCa0h.c0c.h0aCa0h.b0a7b0b.g0aCa0i.a0a7c0a.g0c8a0g.a0a8b7a0a.h0a8a0a8a0f.a0a6b0b.h0a2aFa0a8a0e.a0a6aEa0a.d0a.d0a7c8a0f6aEb0a.c0a7a0b.c0a7a8a"
      "0gEb0a.d0a7b8a0a.b0a8c0d6aEb0b.d0a7c0d6bEh0a.e0a8b0a6aEl0a.g0a8a6aEk0b.i0a6fEe0a.l0c8c6aEc0a.o8a6dEc0a.n0a6a8b6aEc0a.n0a6cEc6a0a.n0a6cEd6a0a.n0a6bEc6a"
      "0b.n0a6cEb6a0a.p0a6bEb6a0a.r0a6aEc0a.r0a6bEb0a.r0a6bEb0a.r0a8a6bEb0a.p0a6bEd0a.p0a6bEc0a.q0a6c0b.s0c.z.o" },
    { 24, 29, 8, 3,
      ".j0f.l0a.d0h.j0a7a0a.b0aCa0h.i0a7b0a.a0aCa0h.i0a8a7a0a.a0aCa0i.i0a7a0a.a0c8a0g.i0a6aEa0a.a0a8a0a8a0f.i0a6aEb0b2aFa0a8a0e.i0bEc0a7c8a0e.j0a6aEb0b7a8a0f"
      ".j0a6aEc6a8c0d.l0a6aEf6c0a.l0a6bEh6a0a.l0a6bEc6cEb0a.l0a6bEb6b8a6aEb0a.k0a6cEa6b8b6aEb0a.j0a6cEb6a8b0a6aEb0a.i0a6bEe6a0b6aEb0a.h0a6bEe6a0a.a0a6aEa0a.i"
      "0a6bEc6a0b.b0a6aEa0a.j0a6bEa0c.c0b6a0a.k0a6aEc0a.b0a8a0a8a0a.k0a6cEa0a.b0a8a7a0a.l0a6cEb0a.a0a8a7a0a.k0a6bEd0a.b0a7a0a.k0a6bEc0a.d0a.l0a6c0b.s0c.z.n" },
    // ---- skin 7: cyan Keen ----
    { 24, 32, 0, 0,
      ".i0f.q0aEa2bFa2aEa0a.o0aEd2aFa2aEa0a.m0a2a8aEc2aFa2aEb0a.l0aEe2aFa2aEb0a.l0aEa2aEa7fEa0a.l0a8a2aEaFa1aFb1aFaEa0a.l0bEbFb7bFbEa0a.l0aEb7aFf7a0a.m0a8a7b"
      "Fd7a0a.o0b7d0b.p0a8b7b8a0a.p0a3aBe3a0a.o0aBg0a.n0aBd0aBc0a.n0aBc0a3aBc0a.n0aBc0a3aBc0a.n0aBc0a3aBc0a.n0a3aBb0a3aBb3a0a.n0b3aBb3cBaFa0a.n0a3aFcBc0aFa0a"
      ".m0a8a3aFbBa0aBa0a7a0a.m0a8a0b8aBa0aBa0b.n0a8a3aBc0aBa0a.o0a8a3aBc0aBa0a.o0a8a3aBc0aBa0a.o0a8a3aBc0aBa5a0a.n0a8a3aBcDa0b5a0a.m0a8a3aBc0aDa0a8a5a0a.k0a"
      "5a0a7d0a5aDa0a5aFa0a.j0aDiFa5a0b.j0a5i0b.f" },
    { 24, 30, 0, 1,
      ".m0f.q0aFf0a.o0aFa2fFa0a.m0aFa2a8a2bEc2aFa0a.k0aFa2a8a2aEa8a2aEc2a0a.k0aFa2a8a2aEe0a8a0a.k0aFa2a8a2a8a2bEa0a7a0a.l0aFa2aEa8a2bEa7aFa1aFa0a.k0aFa2aEb0a"
      "Eb7aFb0a.m0aFa2aEd7aFb0a.n0g7b0a.m0a8dBaFa0c.n0aBf3a0a.n0aBh0a.n0a3aBb0aBd0a.n0a3aBb0aBd0a.n0a3aBb0bBb0aFa0a.m0a3bBb3a0c7a0a.n0a3bBaFc0b.o0c3aFc0a.o0a"
      "3b0b7c0b.n0a8a3a8a3a0cBb0a.m0a5a8a3cBd0a.l0a5aDa7a3f0a.m0a5aDb7a0aDa0a3a0a.l0c5aDb0aDa0c.l0a5b0a5aDb5aDa0a.n0a5c0a5bDbFa0a.m0a5d0d5a0a.n0a5eFa0b.i" },
    { 24, 30, 0, 2,
      ".l0f.q0aFf0a.o0a2fFb0a.m0a2a8a2bEb2bFa2a0a.k0a2a8a2aEa8a2aEb2aFa2a0a.k0a2a8a2aEe0a8b0a.k0a2a8a2a8a2bEa0a7b0a.l0a2aEa8a2bEa7aFa1aFb0a.k0a2aEb0aEb7aFc0a"
      ".m0a2aEd7aFc0a.m0g7c0a.l0b3aBdFa0c.k0bBi0c.i0a3aBj7aFb0a.h0a3aBa0a3a8a3aBe7aFb0a.h0a3bBa8a3bBd0a7bFa0a.h0a3aBb0a3aBe0a3a0b.j0aFc0aBd0c.l0a7aFb0a3cBa0a"
      ".o0c3aBc0a.l0e8a3cBc0a.j0a5b8e3cBc0a.i0a5b0a3a5a0a8b3dBb0a.h0a5c0a3c0a8b3aBc0a.h0a5d0c.a0a8a3aBb0b.i0a5b0a5a0a.b0a8a3aBbDa0a.j0a5aFa0a.b0a8a3bBb0aDa0a"
      ".j0b.b0a5a0a7d0a5aDa0a.m0aDiFa0a.l0a5i0b.c" },
    { 24, 32, 0, 0,
      ".i0f.q0aFf0a.o0aFa2fFa0a.m0aFa2a8a2bEc2aFa0a.k0aFa2a8a2aEa8a2aEc2a0a.k0aFa2a8a2aEe0a8a0a.k0aFa2a8a2a8a2bEa0a7a0a.l0aFa2aEa8a2bEa7aFa1aFa0a.k0aFa2aEb0a"
      "Eb7aFb0a.m0aFa2aEd7aFb0a.n0g7b0a.n0a8cBaFa0c.n0a3aBf0a.o0aBg0a.n0a3aBb0aBd0a.n0a3aBb0aBc0a.o0a3aBb0aBc0a.o0a3aBb3aBc0a.o0a3aBc0d.p0a3bBbFb0a.p0b3bFc0a"
      ".o0a8b0b7c0a.o0b8a3aBa0cBa0a.l0d8a3aBb8aBb0a.k0a5b0b8a3aBb8a3a0a.l0a5b0a8a3bBb0b.n0a8a3e0a.o0a8a5a3dDa0a.o0aDb0a3b0aDa0a.o0a5aDb0b7a5aDa0a.o0a5aDfFa0a"
      ".o0a5f0b.k" },
    { 24, 30, 0, 2,
      ".l0f.q0aFf0a.o0aFa2g0a.m0aFa2b8a2bEc2a0a.k0a2aFa2a8a2aEa8a2aEc0a.k0a2aFa2a8a2aEe8a0a.k0a2aFa2a8a2a8a2bEa7a0a.l0a2aFa2aEa8a2bEa7aFa0a.l0a2aFa2aEb0aEb7a"
      "Fa0a.m0a2aFa2aEd7b0a.k0l.a0b.g0b3c8bBc3a0a.b0aFb0a.e0a3iBb3a0bBaFb0a.e0a3b0b3fBb0aBc7a0a.f0a3b0a3gBc3b0a.h0c3d0a3e0b.k0a3dBa0e.m0a3cBb0a.p0a8b3d0a.o0a"
      "8a3bBd0a.o0a8a3bBe0a.m0c8a3aBb0a3aBb0a.j0b5a3f0a3bBb0a.h0a5aDb3e8c3bBa0a.h0a5aDb5a3c0b8c3b5a0a.h0a5aDb5a0d8b3c0a5a0a.g0a5aDa5aDa5aDa0b5a7d5a8a5a0a.f0a"
      "Da5aDc0aDa0a5hFa0a.f0b5aFa5a0c5h0b.h0c.o" },
    { 24, 32, 0, 0,
      ".f0g.p0aFg0a.n0a7a2fFb0a.l0a7a2a8a2bEc2aFa2a0a.k0a2a8a2aEa8a2aEb0a8b0a.k0a2a8a2aEd0a7b0a.l0a2a8a2a8a2bEaFa1aFb0a.k0a2aEa8a2bEa7aFc0g.g0aEb0aEb7aFc0aBc"
      "Fc0a.e0b2aEd7d0a3cFa7aFb0a.d0a3a0fFa8a3a0gFa0a.c0a3aBfFaBb3a0a.f0a.c0a3aBj3a0a.j0a3aBb0a3aBg0a.i0a3aBb0b3bBf0a.i0a3aBb3a0b3bBc3b0a.i0a3aBc0a.a0a3dBc0a"
      ".i0a3aFc0a8bBg0a.h0aFb7b8a3aBh0a.h0aFb0b8aBd3bBd0a.h0c8a3aBc3a0a3bBc0a.j0a8a3aBb3b0b3aBc0a.i0b3e0a.a0a3d0a.h0aDa8a3d0a.a0aDa8a3b0a.h0a5aDa8a3c0a.a0a5a"
      "Da8c0a.h0a5aDa8b3b0a.a0a5aDa5aDa0a.i0a5aDa8c0a.b0a5a8aDc0a.h0a5bDc0a.b0a5aDa5aDa5aDa0a.h0aDa5aDa5aDa0a.b0a5aDb0b.h0aDa5aDc0aDa.c0a5aFa0a.j0b5aFa5a0b.d"
      "0b.m0c.q" },
    { 24, 32, 0, 0,
      ".f0g.p0aFf2a0a.n0a2gFa2a0a.l0a2a8a2bEc2aFa2aEa0a.k0a8a2aEa8a2aEa7d8a0a.k0a8a2aEcFa1aFb1a0a.l0a8a2a8a2bFb7bFa0a.l0aEa8a2bEaFe0a.l0a2aEa0aEb7aFc7a0a.m0a"
      "Ec8b7c8a0e.g0b3a0c3a7a8c3aBe0b.d0a3bBfFaBb3fBb0a.b0a3aBl0c3bFc0a.a0aFcBa0a3bBg0a.a0bFa7aFb0bFa7b0c3bBf0a.c0cFa0bFa0b.c0a3aBf0a.f0a.a0b.e0a3g0a.n0a8bBf"
      "0a.m0a8aBi0a.l0aBe3bBc0a.i0c8a3aBc3a0a3aBd0a.g0aDa8a3f0a.a0a3aBc0a.f0a5aDa8a3e0a.b0a3d0a.f0a5aDa8b3b0b.c0a3d0a.f0a5aDa8c0a.d0aDa8a3b0a.g0a5bDc0b.b0a5a"
      "Da8c0a.g0aDb5aDa5aDb0a.a0a5cDa0a.i0a5aDc0b.b0a5aDe0a.h0a5aFa5a0a.c0a5cDa5a0a.j0c.e0a5aDb0a.t0a5aFa0a.u0b.i" },
    { 24, 32, 0, 0,
      ".i0g.p0aAaFf0a.n0a7a2gFa0a.l0b2a8b2aEc2aFa2a0a.k0a2a8a2aEa8a2aEb0aFa2a0a.k0a8a2bEd0a7a8b0a.g0a.a0a.a0a8a2a8b2aEa7b1a7a0a.g0aFa0aFa0b2a8b2aEb7aFd0a.e0a"
      "Fd0bEb0aEc7aFc0a.f0a7aFb8aBa0bEd7bFb7a0a.g0a7b8aBc0d8c7a0b.h0a8a3aBa3aBdFaBc8bBa0a.h0b8a3b8aBj0a.i0c3aBg3bBb0a.k0aBg0a3bBa0a.j0a3dBc0a.a0a3aBb0a.i0a3a"
      "Bc3c0a.a0a3bBa0a.h0a8aBg3a0bFc0a.f0b8aBi0bFa7aFb0a.d0aDa8a3cBb3bBd0dFa0a.c0a5aDa8a3e0a3cBc0a.b0a.d0a5aDa8b3c0a.a0a3cBb0a.g0a5aDa8d0a.c0b3bBb0a.f0aDa5a"
      "Dc5aDa.d0a3cBa0a.g0aDa5aDa5aDa0a.e0aDa8a3b0a.f0a5aDc0a.e0a5b8c0a.g0a5aFa5a0a.e0a5aDa5aDa0aDa.h0c.f0a5a8aDc0a.q0a5cDa5a0a.r0a5aDb0a.t0a5aFa0a.u0b.e" },
    { 24, 32, 0, 0,
      ".i0f.q0aEa2aFa2bEa0a.o0aEa2aFa2aEd0a.m0aEb2aFa2aEc8a2a0a.l0aEb2aFa2aEc8aEa0a.l0aEa7fEa8aEa0a.l0aEaFa1aFb1aFaEa2a8a0a.l0aEaFb7bFbEb0b.l0a7aFf7aEb0a.m0a"
      "7aFd7b8a0a.o0b7d0b.q0a8a7b8b0a.p0a3cBc3a0a.o0a3dBc0a.o0a3eBc0a.n0a3c0a3aBc0a.n0a3d0a3aBb0a.n0a3d0a3aBb0a.n0a8a3c0a3aBa3a0a.m0aFa3a8b3aBc0b.l0aFa0a3cFc"
      "3a0a.m0a7a0a3a0a3aFb3a8a0a.n0b3a0a3a8a0b8a0a.o0a3a0a3cBb0a.o0a3a0a3cBb0a.o0a3a0a3cBb0a.n0a5a3a0a3cBb0a.m0a5a0b5a3cBb0a.l0a5a8a0a5a0a3cBb0a.k0a7a5a0a5a"
      "8a0a7d0a5a0a.j0b5a7a5cDf0a.l0b5i0a.f" },
    { 24, 30, 0, 1,
      ".e0f.q0aFf0a.o0aFa2fFa0a.m0aFa2aEb2a8a2cFa0a.l0a2aEc8a2aEa8a2bFa0a.k0a8a0aEb8a2aEc2aFa0a.l0a7a0aEa8a2a8a2cFa0a.k0aFa1aFa7aEa8a2bEa2aFa0a.l0aFb7aEb0aEb"
      "2aFa0a.l0aFb7aEd2aFa0a.m0a7b0g.o0cFa3a8aBb3a0a.o0a3cBd0a.o0a3eBc0a.n0a3c0a3bBb0a.n0a3d0a3aBb0a.m0aFa0a3c0a3aBb0a.m0a7a0a3b0b3aBb0a.n0d3aBd0a.o0aFcBb3a"
      "0b.n0bFc3b0c.m0a3a0a7c0b3a8a0a.m0a3b0cBc5a0a.n0a8a3e7aDa5a0a.n0a8b3b7aDb5a0a.o0b5a0bDb5a0c.o0a5a8aDb5a0a5b0a.n0a5d0a5c0a.o0a7a0c5c0a.n0a7a0a5e0a.f" },
    { 24, 30, 0, 2,
      ".f0f.q0aFf0a.o0aFb2f0a.m0a2aFa2bEa2a8a2c0a.l0a2aFa2aEb8a2aEa8a2b0a.k0a8b0aEb8a2aEc2a0a.l0a7b0aEa8a2a8a2c0a.k0aFb1aFa7aEa8a2bEa2a0a.l0aFc7aEb0aEb2a0a.l"
      "0aFc7aEd2a0a.m0a7c0g.n0cFa3bBd0b.k0c3cBg0b.h0aFb7a3e0aBb3aBb3a0a.g0aFb7a8a3e8a0a8a3aBb0a.g0aFa7b0a8a3e0a8aBc0a.h0b3a0a8a3eBa0aBb3a0a.j0c8b3c0aFc3a0a.l"
      "0c8c0aFb7a0a.n0a3dBa0c.n0a3eBa0c.m0a3f8b0e.i0a8a3d8b0a3c0a5b0a.h0a8a3b8a0a8a0a3a0a3a0a5c0a.h0b3c8a0d5a8a5c0a.h0a5a8a3b8a0a.a0b5d0a.h0a5a0a8a3c8a0a.a0b"
      "7a5a0a.h0a5a8a0a7d0a5a0a.b0b.h0a7a5bDg0a.l0b5i0a.i" },
    { 24, 32, 0, 0,
      ".i0f.q0aFf0a.o0aFa2fFa0a.m0aFa2aEb2a8a2cFa0a.l0a2aEc8a2aEa8a2bFa0a.k0a8a0aEb8a2aEc2aFa0a.l0a7a0aEa8a2a8a2cFa0a.k0aFa1aFa7aEa8a2bEa2aFa0a.l0aFb7aEb0aEb"
      "2aFa0a.l0aFb7aEd2aFa0a.m0a7b0g.o0cFa3a8d0a.o0a3cBd3a0a.n0a3dBd0a.n0a3d0a3aBc0a.n0a3d0a3aBb0a.n0a3d0a3aBb0a.n0a3c0bBc0a.n0dBd3a0a.n0aFbBc3b0a.n0bFc3b0b"
      ".o0b7c0b3b0a.n0a3a0c3c0b.n0a3b8a3cBa0d.m0a3a8a3bBb0b5b0a.m0b8a3bBb0a5b0a.o0a3cBb8a0a.p0a5a8a3c5a8a0a.o0a5a0a3b0aDb0a.n0a5a8a7a0bDb5a0a.m0a7a5bDd5a0a.n"
      "0b5f0a.d" },
    { 24, 30, 0, 2,
      ".f0f.q0aFf0a.o0a2gFa0a.m0a2aEb2a8a2dFa0a.l0aEc8a2aEa8a2bFa2a0a.k0a8aEb8a2aEc2aFa2a0a.l0bEa8a2a8a2cFa2a0a.l0aFa7aEa8a2bEa2aFa2a0a.l0aFa7aEb0aEb2aFa2a0a"
      ".l0a7bEd2aFa2a0a.k0b.a0l.h0aFb0a.b0a3aBc8bBc0b.f0aFbBa0b3aBg3bBb0a.e0a7a3bBa0aBh0b3aBa0a.f0a3bBj0a3b0a.h0b3bBb3a0a3aBc0c.k0a3b0b3bBc0a.n0d3bBc0a.q0a8b"
      "3d0a.p0a3cBc3a0a.n0a3dBc3a0a.m0a3c0a3aBb3a0c.k0a3d0a3bBd5a0b.i0a3c8c3bBcDb5a0a.g0a5a3b8c0b3c5aDb5a0a.f0a5a0a3c8b0d5aDb5a0a.f0a5a8a5a7d5a0bDa5aDa5aDa5a"
      "0a.e0a7a5h0aDa0aDc5aDa0a.e0b5h0c5aFa5a0b.s0c.f" },
    { 24, 32, 0, 0,
      ".k0g.p0aFg0a.n0aFb2g0a.l0a2aFa2aEb2a8a2d0a.k0a8b0aEb8a2aEa8aEa2a0a.l0a7b0aEa8a2aEb2b0a.k0aFb1aFa7a8a2a8a2aEa2a0a.f0gFc7aEa8a2bEa2a0a.e0aFcBc0aFc7aEb0a"
      "Ea2a0a.e0aFb7aFa3c0a7c0aEd0c.d0aFa0g3a8a7b0dBb0a.e0a.f0a3b8a7a3cBd0a.k0a3hBd0a.j0a3h0a3aBb0a.j0a3gBa0b3aBb0a.i0a8b3dBa0b3aBc0a.h0a3c8b3b0a.a0a3aBc0a.g"
      "0a3gBb0aFc3a0a.h0a3hBb7bFb0a.g0a3dBa3eBa0bFb0a.g0a3cBb0a3dBb0c.h0a3cBa0b3eBa0a.j0a3cBa0a.a0a3dBa0b.j0a3bBaDa0a.a0a3cBbDa0a.i0a8cDa5a0a.a0a3cBaDa5a0a.i"
      "0aDa5aDa5a0a.a0a3b8bDa5a0a.h0aDc8a5a0a.b0a8cDa5a0a.g0aDa5aDa5aDa5a0a.b0aDc5b0a.h0bDb5a0a.b0aDa5aDa5aDa0a.j0aFa5a0a.cDa0aDc5aDa0a.j0b.d0b5aFa5a0b.s0c.d" },
    { 24, 32, 0, 0,
      ".k0g.p0a2aFf0a.n0a2aFa2g0a.l0aEa2aFa2aEd8a2b0a.k0a8a7dEb8a2aEa8a0a.l0a1aFb1aFaEa8a2aEb0a.l0aFa7bFbEa8a2a8a2a0a.l0aFeEb8a2b0a.l0a7aFc7a8aEa0aEb0a.h0e7d"
      "8a0aEc0a.g0bBe3a8c7a3a0f.d0aBb3g8a7a3bBf0a.b0aFc3b0c8a3hBd0bFb7aFa0b.a0a8b3fBa0a3aFc0bFa0c.c0a8a3fBa0c7bFa0a.a0a.f0a8a3eBa0a.c0bFa0a.h0a8d3aBb0a.e0b.h"
      "0a8a3fBa0a.m0a8a3gBb0a.l0a8a3c8a3cBb0a.k0a8a3cBa0a8a3cBb0c.h0a8a3bBa0a.a0a8a3cBb8aDa0a.g0a8a3bBa0a.b0a8b3bBa8aDa5a0a.f0a8a3bBa0a.c0b8a3a8bDa5a0a.g0a8a"
      "3a8aDa0a.d0a8cDa5a0a.g0a8cDa5a0a.c0aDc5b0a.g0bDa5c0a.bDb5aDa5aDb0a.f0aDe5a0a.b0bDc5a0a.g0b5aDa5c0a.c0a5aFa5a0a.i0bDb5a0a.e0c.k0aFa5a0a.u0b.m" },
    { 24, 32, 0, 0,
      ".i0g.p0aFg0a.n0aFb2g0a.l0a2aFa2aEb2a8b2b0a.l0a2aFa0aEb8a2aEb2b0a.k0a8b7a0aEa8a2b8b2a0a.l0a7a1aFa7aEa8a2b8a2a0a.a0a.a0a.g0aFd7aEb8b2b0bFa0aFa0a.g0aFc7a"
      "Ec0aEb.a0aFd.g0a7aFb7bEd0bBa8aFb7a.g0b7a3a8a0fBb8a7b0a.e0bBa3d8a7aBd3aBa3a8a0a.e0aBa3iBb3b8a0b.e0aBa3c8a3h0c.g0a3c0b3fBa0a.i0a3c0a.a0a8a3eBa0a.i0a3c0a"
      ".a0a8b3aBd0a.i0aFc0b3aBh0a.g0aFb7aFa0bBj0b.e0aFa0d3bBb8a3aBb3bBa8aDa0a.e0a.b0a3e8a0a3dBa8aDa5a0a.g0a3d8a0a.a0a3c8bDa5a0a.f0a8a3c0b.c0a8dDa5a0a.f0a8a3c"
      "0a.dDa5aDc5aDa0a.e0a8a3a8aDa0a.e0aDa5aDa5aDa0a.f0a8c5b0a.e0aDc5a0a.fDa0aDa5aDa5a0a.e0a5aFa5a0a.g0aDc8a5a0a.f0c.h0a5aDa5c0a.r0aDb5a0a.s0aFa5a0a.u0b.q" },
    { 24, 30, 0, 2,
      ".i0f.q0aEa2aFb2aEa0a.o0aEa7fEa0a.m0a2aEaFa1aFb1aFaEa2a0a.l0a2aEaFb7bFbEa2a0a.l0a2aEaFfEa2a0a.l0aEb7aFd7aEb0a.l0a6a8a7f8a6a0a.m0a6a8a7bFa7a8a6a0a.o0a8b"
      "7b8b0a.o0a3aBf3a0a.m0aBj0a.l0aBj0a.k0a3aBa8a3aBe8a3aBa0a.j0a3aBa8a3aBe8a3aBa0a.j0a3aBa0a3aBe0a3aBa0a.j0a3aBa0a3aBe0a3aBa0a.j0a3aBa8a0aBd3a0a3aBa0a.j0a"
      "3aFa7a0aBe3aFb0a.j0aFb7a0aBb3aBb3aFb0a.k0aFb0aBa3a0a3aBb0b.m0a3aBb3a0a3aBb0a.n0a3aBb3a0a3aBb0a.n0a3aBb3a0a3aBb3a0a.l0b3aBb3a0a3aBb3a0a.k0aDa0a3aBb3aDa"
      "0aDaBa3aDa0a.k0aDaBcDa0bDb0aDa0a.k0a5aDc5a0aDa5aDb5a0a.k0aDbFaDb0aDcFaDb0a.j0a5e0a5f0a.d" },
    { 24, 32, 0, 0,
      ".i0f.q0aEa2aFb2aEa0a.o0aEb2aFb2aEb0a.m0aEc2aFb2aEc0a.l0a2aEb2aFb2aEb2a0a.l0aEb7fEb0a.l0a2aEaFa1aFb1aFaEa2a0a.l0a2aEaFb7bFbEa2a0a.l0aEbFfEb0a.l0b8a7aFd"
      "7a8a0b.m0b8a7d8a0b.o0a8b7b8b0a.n0b3aBf3a0b.k0a3aBk0a.i0a3aBb3aBf3aBc0a.g0a3aBa3aBa8a3aBd3a8a3aBc0a.f0a3aBa0b8a3aBd3a8a0b3aBa0a.f0a3b0c3aBd3a0a3aBb3a0a"
      ".g0a8bFa7a3aBd3a7aFa7a3a0a.j0aFb3aBd3aFb0b.l0b3aBe3a0a.o0a3aBb3aBc0a.o0a3aBa3a0a3aBb0a.n0a3aBb3a0a3aBb0a.n0a3aBb3a0a3aBb0a.n0a3aBb3a0a3aBb3a0a.l0b3aBb"
      "3a0a3aBb3a0a.k0aDa0a3aBb3aDa0aDaBa3aDa0a.k0aDaBcDa0bDb0aDa0a.k0a5aDc5a0aDa5aDb5a0a.k0aDbFaDb0aDcFaDb0a.j0a5e0a5f0a.d" },
    { 24, 32, 0, 0,
      ".i0f.q0aEb2aFa2aEa0a.o0aEd2aFa2aEa0a.m0a8a2aEa7fEa0a.i0d2aEbFa7aFb7aFaEa0a.h0aFc0aEcFb7bFbEa0a.h0aFb7a0a2bEaFfEa0a.h0aFa7a8a0a8aEbFb4bFbEa0a.g0a3bBa0b"
      "EbFbCa4aCaFaEa7a0a.g0a3bBa0a.a0a7bFd7b0a.i0a3aBb0a.a0a8a7d8a0a.j0a3bBb0b8b7b8b0a.k0a3bBi3a0b.b0b.f0a3cBj0bFb0a.f0a8a3bBg3aBb0a3aFb0a.f0b3bBe8a3bBb8aFb"
      "0a.g0a8a3aBe8a0a3d0b.h0a8a3aBe0a.a0d.k0a8a3aBd0a.o0a3cBc3a0a.o0a3aBg0a.n0a3aBc0aBc0a.n0a3aBc0aBc0a.m0a3aBc3a0a3aBc0a.l0a3aBc3a0a3aBc0a.l0a3aBc0a.a0aBb"
      "3a0a.k0b3aBb3a0a.a0aBb3a0a.j0aDa0a3aBb3aDa.a0aDaBa3aDa0a.j0aDaBcDa0a.a0aDb0aDa0a.j0a5aDc5a0bDa5aDb5a0a.j0aDbFaDb0bDcFaDb0a.i0a5e0b5f0a.d" },
    { 24, 20, 0, 12,
      ".i0f.q0aEa2aFb2aEa0a.o0aEb2aFb2aEb0a.m0aEc2aFb2aEc0a.l0a2aEb2aFb2aEb2a0a.k0aFb0aEa2aFb2aEb2a0a.h0b3bFb0a7fEa2a0a.g0a3cBa7b0a7a1a7aFa1aFaEa8a0b.f0a3aBb"
      "0c8a7aFa7bFb8aEaBb0b.d0a8a3c0b8a7aFd7a8a0a3a0aFb0a.d0c8b3a0a8a7d8a3b0bFb0a.f0b8e3b8a3a8c0a7b0a.e0a3cBa3a8d3aBd0c.e0a3aBe3a8b3aBf0a.a0a.c0a3aBd3a0d3bBa"
      "3aBa0aDaBa3aDa0a.aDa0a3aBb3aDaBa0a.c0cBb0aDb0aDa0a.a0aDaBcDa5aDa0a.e0a3aBaDa5aDb5a0a.a0aDc5aDa5b0a.f0aDdFaDb0bDaFaDb5a0b.g0a5g0b5d0a.r" },
    { 24, 28, 0, 4,
      ".i0f.q0aEa2aFb2aEa0a.o0aEa2aFb2aEc0a.m0aEb2aFb2aEd0a.l0aEb2aFb2aEc2a0a.l0aEa7fEa2aEa0a.l0aEa7a1aFb1a7aEa2aEa0a.l0aEa7aFa7bFbEa2b0a.l0a6a7aFeEa0aEa0a.h"
      "0e8bFd7a8aEa0a.h0a7aFb7a3a0a8b7dFa0b.h0a7b0a7a0a3c8a7b8bBa3a0a.h0b.a0c3eBe0a.m0a8a3fBc0b.l0a8a3c8b3bFb7a0a.l0a3dBa0aFa0a7aFa7a0a.j0a8a3cBc0a.a0c.j0a8a"
      "3eBb3a0a.l0a8a3c0a3aBd0a.l0a8a3b0b3aBd0a.l0a8a3c0a3aBe0a.l0b3bDa0a3aBd0a.k0aDb3aDa0b3aBd0a.l0aDaFaDb0cDaBa3aDa.l0a5d0cDb0aDa0a.q0aDa5aDb5a0b.p0aDcFaDb"
      "0a.p0a5f0a.b" },
    { 32, 22, 0, 1,
      ".l0g.x0aEa2aAaFaAa2aEa0a.v0aEb2aAaFaAa2aEb0a.u0aEb2aAaFaAa2aEb0a.t0a2aEb0bFa0bEb2a0a.s0aEb0aFb0aFb0aEb0a.a0a.a0b.i0a.a0a.b0a2a0aFa1a3aFa1a3aFa0a2a0a.a"
      "Fa0aFb0a.g0aFa0aFa0a.a0a2a0aFa1bFa1bFa0a2a0bFb7aFb0a.e0aFd0cEa0a7aFb7aFb7a0aEa0a3aFa7cFa0a.e0aFc7a0a3a0bEa7b0c7a0aEa0a3aBaFb7aFa0a.g0aFa7a8a0aBa3b0a8a"
      "Fa8cFa3a0aBb3b7a0b.i0d3aBc8bFcBb3b0d.n0c8a3h0c.p0a.c0a8b3e0c.c0a.a0b.h0b5a.a0a3aBa0a8e0aBc0b.aDa0aDb0a.f0aDaFaDa0aDaBd8b0aBg0bDaFaDb0a.e0aDdBg3bBeDe5b"
      "0a.e0a5cDbBc3aBa3e0a3bBcDa5b0a.g0a5cDa3c0a3d0d3bBaDb5b0a.h0a5cDa0b.a0d.d0b3aDa5b0a.j0a5b0b.l0aDa5b0a.k0c.n0c.e" },
    { 24, 25, 0, 7,
      ".f0f.q0aEa2aFb2aEa0a.o0aEb2aFb2aEb0a.m0aEc2aFb2aEc0a.l0a2aEa0bFa0bEb2a0a.l0aEa0aFb0aFb0aEb0a.l0bFb1a9bFb0aEa0a.l0bFb1cFb0a2a0a.l0aEa0aFb0aFb0aEa2a0a.m"
      "0a8a0bFa0b8aEa0a.n0b7aFa0aFb8a0b.m0a3b8a0aFb0a3a0aBa0a.l0a3d0b3bBb0a.l0a3aBa0b8b0bBb0a.l0a3aFb3fBa0a.m0a7aFa0aFa7bFa3a0b.m0b3b8a7a8a7a0b.n0a3a0fBa0a.n"
      "0aBa3c0a3bBa0a.m0a3bBc0aBc0a.l0a3bBd0aBd0a.k0a3dBa3a0a3aBd0a.i0aDb3aDa3aDa0bDa3bDaBaDa0a.h0a5aDd5a.b0aDa5aDc0a.i0a5aDaFaDa0a.b0aDaFaDb0a.h" },
    { 32, 30, -8, 2,
      ".p0f.y0a7aFe0a.w0a7aFa2f0a.u0a2aFa2bEa2a8a2c0a.t0a2aFa2aEb8a2aEa8a2b0a.s0a8b0aEb8a2aEc2a0a.t0a7b0aEa8a2a8a2c0a.s0aFb1aFa7aEa8a2bEa2a0a.m0a.f0aFc7aEb0a"
      "Eb2a0a.h0a.a0c7a0a.e0aFc7aEd2a0a.g0bFa0aEb7c0f7c0h.f4b7a0a7a0bFa7b8a0aBc0c7a3bBe0b.f0a.a0c8aFb7a0a3d8b3bBb3aBb3c0a.j0aFc0f8a3gBbFa3a0a.j0c.f0a8b3c8a0a"
      "7aFb7a0a.t0a3a8a3cBa0aFb0a.u0a8a3e0c.w0a3e0a.x0a3cBb3b0a.w0a3bBd3a0a.v0a3bBe3a0a.u0a3bBc3bBa0b.u0a3bBb3b0aBa0aBa0b.a0a.p0a3bBb3a0b8b3d0a5a0a.n0b3bBb8a"
      "0b8d3c5a0a.m0aDa0a3cBa8a0a.a0d5a8b5a0a.m0aDa0a3cBa8a0a.c0a5a8b5b0a.l0aDa5a0a7d0a5a0a.a0a7a8a5c0a.l0aFaDi0a.a0a5d0a.n0a5i0a.i" },
    { 32, 31, -8, 0,
      ".p0g.x0aFbAb2c0a.v0aFa2bEa2a8a2c0a.t0a2aFa2aEb8a2aEa8a2b0a.s0a8b0aEb8a2aEc2a0a.t0a7b0aEa8a2a8a2c0a.s0aFb1aFa7aEa8a2bEa2a0a.m0a.f0aFc7aEb0aEb2a0a.h0a.a"
      "0c7a0a.e0aFc7aEd2a0a.g0bFa0aEb7c0f7c0g.g4b7a0a7a0bFa7b8a0aBc0c8b3bBc0c.f0a.a0c8aFb7a0a3iBg0b.i0aFc0e8a3kBaFa0a.i0c.d0a8b3g0a7aFd0a.p0a8a3f0c7bFb0a.p0a"
      "8b3dBa0a.b0cFa0a.q0a8a3eBa0a.d0a.q0a3b8a3c8aBa0a.u0a3gBb0a.u0a3aBb3dBb0a.t0a3aBc3a0a3bBc0a.s0a3aBb3a0a.a0a3bBb0a.s0a3d8aDa0a3cBb0b.r0b8cDa5a0a3cBa8aDa"
      "0a.r0b5d0a3d8aDa5a0a.p0aDb5aDb5a0b3b8bDa5a0a.q0a5aDa5c0a.a0a8cDa5a0a.r0aDb5a0a.a0bDc5b0a.r0aFa5a0a.a0aDb5aDa5aDb.t0a.e0aDc5a0a.z0a5aFa5a0a.c" },
    { 32, 29, 0, 2,
      ".l0f.y0aEa2aFb2aEa0a.w0aEb2aFb2aEb0a.v0aEb2aFb2aEb0a.u0a2aEb2aAb2aEb2a0a.t0a2aEb8aAb8aEb2a0a.t0a2aEa7fEa2a0a.t0aEbFa1aFb1aFaEb0g.o0aEaFb7bFbEa0b3aBb3a"
      "BaFa0a.n0a7aFf0aBc3b0a7bFa0a.n0a7aFd7aBa3d0eFa0a.l0a3j0b.e0a.m0a3aBd3d0a.u0a3aBe3c0a.u0a3aBb3aBc3b0a.u0a3aBb3a5aBa8b3aBa0a.u3bBa0aBg0a.t0a3a0cBa3bBc0a"
      ".t0a3aFb0a3dBc0a.r0dFb0b3cBb0a.q0b3a0b7b8a0c3cBa0a.o0a5a3b0a7cFa0a.a0a3cBa0a.o0a5a3b0a7bEaFa0a.a0b3c0b.n0a5a3b0a7a0b7a0a.a0a5aDb5aDb.n0a5b3b0aFb0a.b0a"
      "5cDa5a0a.m0a5bDc0b4aFa0a.b0a5aDb0a.n0aDb5aDa5aDa0a4a0a.d0a5aFa.p0a5aDc0c.y0a5aFa5a.s" },
    { 24, 40, 0, -8,
      ".j4a0a.v4a0a.u0a7aFa0a.u0b.u0a7b0a.t0a7b0a.s0aFb7a0a.s0aFc0a.s0aFb0e.p0a7aFa0aFb2aEa0b.n0d8cEc0a.m0dFd7aEa2a0a.l0a3aBa0a1aFb1aFaEa8a0a.l0a3aBa0aFa7bFb"
      "Ea8a0a.l0a3aBa0aFeEa0b.l0a3aBa0aFd7aEb0a.l0a3aBa0a7eEa0a.m0a3aBa0a7bFa7b0a.n0a3aBb8b7a3b0a.n0a3aBh0b.l0a3aBj0a.k0a3bBe3bBc0a.k0a3aBd3b0a3bBb0a.j0a8a3a"
      "Bc3a0a.a0a8a3aBa0a.j0a3bBc3a0a.a0a7aFbBa0a.h0a3bBd8a0a.b0bFb0a.h0a3bBf0a.b0a7aFa0a.h0a3aBh0a.b0b.h0a3bBb3a0a3aBd0a.k0a3bBb0a.a0a3aBc0a.k0a3bBb0a.b0a3a"
      "Bc0a.j0a3bBa3a0a.b0a3aBc0a.j0a3aBb3a0a.c0a3bBa0b.i0a3aBb0a.d0a5aDd0a.h0a3c0a.d0a5bDa5a0a.h0a5bDc0b.c0a5aDb0a.h0aDb5aDa5aDb0a.c0a5aFa.j0a5aDc0b.r0a5aFa"
      "5a0a.t0c.l" },
    { 24, 40, 0, -8,
      ".k4a0a.v4a0a.u0a7aFa0a.u0b.u0a7b0a.t0a7b0a.s0a7aFb7a0a.r0aFd0a.q0aFb8bFa3a0a.o0bFb0b3bBa0a.m0eFb0a3aBa0a.m0a3a0b7d0a3aBa0a.k0a3aBb0a1aFb1a0a3aBa0a.k0a"
      "3aBb0aFa7bFa0a3aBb0a.j0a3aBb0aFd0a3bBa0a.j0a3aBa3a0aFd0a3bBa0a.j0a3aBb0a7d0a3bBa0a.j0a3aBb0a7bFa7a8a3aBb0a.j0a3aBc0a7aFb0a3aBb0a.j0a8a3aBc3dBa3a0a.l0a"
      "3aBe3cBa0a.l0a3bBc3dBa0a.l0a3cBa3cBa3a0a.n0a3aBa3aBa3aBa3aBa0a.n0a3bBa3aBd0a.n0a3aBa3aBe0a.n0a7a3aBf0a.n0a3bBe3a0a.n0a3bBf0a.m0a3bBc0aBc3a0a.l0a3bBc0a"
      "3aBb3a0a.l0a3bBb3a.a0aBc3a0a.k0a3aBb3a0a.a0a3aBb3a0a.j0a3bBb3a0a.a0a3aBb3a0a.j0a3bBb3a0a.a0a3aBc0b.g0aDa0a3aBb3aDa0a.b3a0aDaBa3aDa0a.g0aDa3cDa0a.c0bDb"
      "0aDa0a.g0a5aDc5a0a.b0aDb5aDb5a0a.g0aDbFaDb0a.b0a5aDcFaDb0a.f0a5e0a.b0a5g0a.b" },
    { 32, 30, 0, 2,
      ".j0f.y0aFf0a.w0aFa2fFa0a.u0aFa2a8a2bEc2aFa0a.s0aFa2a8a2aEa8a2aEc2a0a.s0aFa2a8a2aEe0a8a0a.s0aFa2a8a2a8a2bEa0a7a0a.t0aFa2aEa8a2bEa7aFa1aFa0a.s0aFa2aEb0a"
      "Eb7aFb0a.f0a.n0aFa2aEd7aFb0a.e0a7a0c.a0a.i0p7cEb0aFa0b.e0b3dBi0a8aFc0b7a0a7a4b.d0a3eBc3g0a7aFb8a0c.a0a.e0a3eBa3d8a0f7c0a.j0a3b0a3e8aBa0a.f0c.l0c3dBb0a"
      ".x0a3eBa0a.x0a3cBb0a.x0a8b3cBb0a.w0a8a3dBc0a.v0a8b3dBb0a.v0b3fBb0a.q0a.a0b3a0a3a0a3dBb0a.p0a5a0a8d3b0a8a0a3bBb0a.o0a5b8b3b0a3a0b8a3bBb0a.o0a5b8a5a0d.a"
      "0a3cBa0aDa0a.n0a5b8b5a0a.b0b3bBb0aDa0a.o0a5c8a7a0b5a0a7d0a5aDa0a.o0a5d0bDiFa0a.t0a5i0a.m" },
    { 32, 31, 0, 0,
      ".j0f.y0aFf0a.w0aFa2fFa0a.u0aFa2a8a2bEc2aFa0a.s0aFa2a8a2aEa8a2aEc2a0a.s0aFa2a8a2aEe0a8a0a.s0aFa2a8a2a8a2bEa0a7a0a.t0aFa2aEa8a2bEa7aFa1aFa0a.e0a.m0aFa2a"
      "Eb0aEb7aFb0a.e0a7a0c.a0a.i0aFa2aEa0l7cEb0aFa0b.g0b3cBh0a8aFc0b7a0a7a4b.e0b3dBc3f0a7aFb8a0c.a0a.f0a3fBa3c8a0e7c0a.k0a3c0a3f0a3a.d0c.m0c8a3e8a0a.w0a3e8b"
      "0a.w0a3e8a0a.w0a3gBa0a.v0a3bBg0a.u0a3aBd3aBc0a.t0a3bBc0a3bBc0a.s0a3aBc0a.a0a3bBb0a.q0b3aBd0b3bBc0a.p0aDa8a3bBa3a0a5aDa8cBa0a.p0a5aDa8a3d0a5d0b.q0a5aDa"
      "8b3b0b5aDb5aDb0a.p0a5aDa8c0a.a0a5cDa5a0a.q0a5bDc0b.a0a5aDb0a.r0aDb5aDa5aDb0a.a0a5aFa0a.s0a5aDc0b.z0a5aFa5a0a.x" },
    { 24, 32, 0, 0,
      ".i0f.c0a.m0aFe7a0a.a0aFa0a.k0a2fFb0bFa0a.j0a2a8a2bEb2bFa2a0aFa0a.i0a2a8a2aEa8a2aEb2aFa2a0c.i0a2a8a2aEe0a8b0a.k0a2a8a2a8a2bEa0a7b0a.l0a2aEa8a2bEa7aFa1a"
      "Fb0a.k0a2aEb0aEb7aFc0a.m0a2aEd7aFc0a.a0a.l0f7c0bFa0a.k0a3aBcFa0cFc0a.j0a3bBhFb0a.j0a3cBf3a7b0a.j0a3i0c.j0a3dBa8b0c.m0a3cBd0a.o0a8a3bBc0a.p0a8b3dBa0a.o"
      "0a8a3bBc0b.p0a3bBe0a.o0a8b3aBe0a.o0a8a0a3bBc0a.n0a8a0a8a3e0a.n0a5a0a8b3d0a.o0a5b3d0a.p0a5aDa7b3a0a.q0a5bDa5a8a3aDa.q0a5bDa8a5aDa0a.q0b5aDcFa0a.r0a5c0b"
      ".s0c.i" },
    { 24, 28, 0, 0,
      ".i0f.a0c.m0aFf0aFc0a.k0a2fFb0aFb0a.j0a2a8a2bEb2bFa2aBaFa0a.i0a2a8a2aEa8a2aEb2aFaBb3a0a.i0a2a8a2aEe0a8aBa3b.j0a2a8a2a8a2bEa0a7bBa3aFa0a.i0a2aEa8a2bEa7a"
      "Fa1aBb3aFa0a.i0a2aEb0aEb7aFaBb3a0b.k0a2aEd7aBc3a0a.m0eBc3a0a.n0a3bBd3b0a.n0a3aBd3b0a.o0a3bBc8a0a.o0a3e8a3a0a.o0a8a3e8b0b.m0a8b3b8bBd0a.l0a8a3aBi0a.k0a"
      "8a3d8a3bBc0a.k0a8c3a0b8a3d0a.l0a8a0c8a3d0a.n0a5b3d0b.o0a5aDa7b3a0a.q0a5bDa5a8a3aDa.q0a5bDa8a5aDa0a.q0b5aDcFa0a.r0a5c0b.s0c.h" },
    { 24, 32, 0, 0,
      ".j0f.q0aFf0a.o0a2fFb0a.m0a2a8a2bEb2bFa2a0a.k0a2a8a2aEa8aEc2aFa2a0b.j0a2a8a2aEe0a8bFb0a.i0a2a8a2a8a2aEb0a7b0aFb0a.i0a2aEa8a2bEa7aFa1aFa7aBaFa0a.i0a2aEb"
      "0aEb7aFc0aBa3a0a.j0a2aEd7aFcBb3a0a.k0f7cBbFa0a.k0aBdFa0bBb3aFa0a.k0aBi3a0a.k0aBi3a0a.l0aBc3f0a.m0aBd3a8c0a.m0aBd3c0a.o0aBd3b0a.p0a8b3dBa0a.o0a8a3bBc0b"
      ".p0a3bBe0a.o0a8b3aBe0a.o0a8a0a3bBc0a.n0a8a0a8a3e0a.n0a5a0a8b3d0a.n0b5b3d0a.p0a5aDa7b3a0a.q0a5bDa5a8a3aDa.q0a5bDa8a5aDa0a.q0b5aDcFa0a.r0a5c0b.s0c.h" },
    { 24, 28, 0, 0,
      ".j0f.q0aFf0a.o0aFa2fFa0a.m0aFa2a8a2bEc2aFa0a.k0aFa2a8a2aEa8a2aEc2a0a.k0aFa2a8a2aEe0a8a0a.k0aFa2a8a2a8a2bEa0a7a0a.l0aFa2aEa8a2bEa7aFa1aFa0a.k0aFa2aEb0a"
      "Eb7aFb0a.a0a.k0aFa2aEd7aFb0bFa0a.k0g7b0bFa0a.k0a8a3bBg0a.l0a3aBj0a.k0a3bBd3e0a.k0a3b8e0d.m0a3dBa8b.p0a3cBf0a.m0a8a3eBd0b.l0a8c0a3bBc0aBa0a.l0c8a3d0a3a"
      "Ba0a.n0a8b3a0b3bBa0a.m0a5bDb3cBa0a.n0a5dDa3aDa0a5a0a.m0a5eDb0a5a0a.n0a5eDb0a.p0b5dFa0a.r0a5c0a.t0c.d" },
    { 24, 27, 0, 0,
      ".h0e.r0a2aFa2aEb.q0aEb2aFa2aEa.p0aEd2aFa2a.p0a2aEc2a7b.p0aEb7cFa1a.p0a2aEaFa1aFb7a.q0aEbFa7bFa.q0aEa0bFc.r0a7aFa0d.d0b.k0a7aFaBd0dFa7a0a.j0a7aFaBh3a0b"
      ".k0b3dBd3b0a.j0aBb3c0a3f0a.k0a3a8a0f3c0a.l0a3a8b.d0c.l0aBe0a.b0c.l0aBe3a0bBc0a.k0a3aBc3b0aBe0a.k0a3d0aBe3a0a.j0b8a3a0bBd3b0a.j0aDd3aBc3aDa5c0a.i0a5aDb"
      "5aDa3c0bDb5a0a.i0a5bDb5a3a0c3aDb5a0a.j0a5bDaFa0a.b0aDaFa5b0a.k0a5bDb0a.b0aDa5a0a.m0d.d0b.d" },
    { 24, 28, 8, 0,
      ".j0d.t2d0a.sEa8a2bEa0a.r8a2aEa8a2b0a.q8a2aEc2aFa0a.p8a2a8a2cFa0a.pEa8a2bEa2aFa0a.pEb0aEb2aFa0a.j0a.eEd2aFaAa0a.i0aFa0a.g2aFaAa0a.j0aFa0k.l0aBi8a0a.k0a"
      "Bk0a.k0a3eBf0a.l0d8eBb0a.o8bBa3bBb0a.m0a3aBh0a.k0b3aBi0a.j0a3a0a3bBa3b0a8c0a.k0a3b0a3d8a0c.l0a3c0b3a8b0a.o0a3cBaDb5b0a.m0a5a0aDa3aDa5d0a.m0a5a0aDb5e0a"
      ".n0aDb5e0a.o0aFa5d0b.q0a5c0a.t0c.q" },
    { 24, 27, 0, 0,
      ".o0e.r0aEc2aFa0a.p0a8a2aEb2aFa2a0a.n0a2b8aEa2aFa2aEb0a.m0a2aEa8aEa2aFa2aEb0a.l0a2a8aEc2aFa2aEb0a.l0a8bEb2aFa2aEb0a.m0a2aEc2aFa2aEb0a.m0bEb2aFa2aEb0a.j"
      "0a7aFa0a3b0bFa2a7a0b.k0a7a3aBc3b0cBa3a0a.j0a7aBk0a.k0aBk0a.j0aBb3aBh3a0a.k0a3a8aBg3a8a0a.l0a3bBe3b0a.l0a3aBi0b.k0a3bBg3bBa0a.j0a3l0a.k0b3b.d3a8a3b0a.j"
      "0b8a0b.e0a8a0a.j0a5b8c.e8a0a5a0a.i0a5b8c.e8a5b0a.i0a5e.f5b0a.j0a5d.f5b0a.k0a5c.f5a0a.m0c.f0a.d" },
    { 24, 32, 8, 0,
      ".d0a.c0f.m0aFa0a.a0aFf0a.l0aFa0bFb2f0a.k0aFa0a2aFa2bEa2a8a2c0a.j0c2aFa2aEb8a2aEa8a2b0a.k0a8b0aEb8a2aEc2a0a.l0a7b0aEa8a2a8a2c0a.k0aFb1aFa7aEa8a2bEa2a0a"
      ".l0aFc7aEb0aEb2a0a.j0a.a0aFc7aEd2a0a.j0aFa0b7c0g.j0aFc0cFaBd0a.k0aFbBj0a.j0a7b3aBi0a.k0c3fBc0a.n0c8b3bBc0a.o0a3cBd0a.p0a3bBd0a.o0aBa3d8b0a.o0bBc3b8a0a"
      ".n0aBe3b0a.n0aBe3a8b0a.n0aBc3b0a8a0a.o0a3e8a0a8a0a.n0a3d8b0a5a0a.o0a3d5b0b.p0a3a7bDa5a0a.pDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc5a0b.p0b5c0a.t0c.m" },
    { 24, 29, 8, 0,
      ".d0c.a0f.m0aFc0aFf0a.l0aFb0aFb2f0a.k0aFaBa2aFa2bEa2a8a2c0a.j0a3aBbFa2aEb8a2aEa8a2b0a.j3bBa8a0aEb8a2aEc2a0a.i0aFa3aBa7b0aEa8a2a8a2c0a.i0aFa3aBb1aFa7aEa"
      "8a2bEa2a0a.j0b3aBbFa7aEb0aEb2a0a.k0a3aBc7aEd2a0a.m0a3aBc0e.n0a3bBf0a.o0a3bBf0a.o0a3bBe0a.p0a8a3aBd0a.p0a3a8a3bBc0a.m0b8b3cBc0a.l0aBd8b3d0a.k0aBi3b0a.k"
      "0aBc3b8a3d8a0a.k0a3d8a0b3a8c0a.l0a3d8a0c8a0a.n0b3d5b0a.q0a3a7bDa5a0a.pDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc5a0b.p0b5c0a.t0c.m" },
    { 24, 32, 8, 0,
      ".h0f.q0aFf0a.o0aFb2f0a.m0a2aFa2bEa2a8a2c0a.k0b2aFa2aEb8a2aEa8a2b0a.i0aFb8b0aEb8a2aEc2a0a.i0aFb0a7b0aEa8a2a8a2c0a.i0aFaBa7aFa1aFa7aEa8a2bEa2a0a.i0a3aBa"
      "0aFc7aEb0aEb2a0a.i0a3aBbFc7aEd2a0a.j0aFaBb7c0f.k0aFa3aBb0bFaBd0a.l0a3aBi0a.m0a3aBi0a.m0a3fBc0a.n0a8c3aBd0a.p0a3cBd0a.p0a3bBd0a.o0aBa3d8b0a.o0bBc3b8a0a"
      ".n0aBe3b0a.n0aBe3a8b0a.n0aBc3b0a8a0a.o0a3e8a0a8a0a.n0a3d8b0a5a0a.o0a3d5b0b.p0a3a7bDa5a0a.pDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc5a0b.p0b5c0a.t0c.m" },
    { 24, 37, 8, -7,
      ".i4a0a.v4a0a.u0aFb0a.u0b.u0a7b0a.t0a7aEa0a.t0a7aEa0a.s0aFa0g.n0aFa0bFf0b.l0aFa0aFa2fFa0a.m0b2aEc2a8a2bFa0a.l0a8bEb2a8a2a8a2aFa0a.k0a7aFa1aFa2a8aEc2bFa"
      "0a.k0aFc2a8a2a8a2cFa0a.j0aFc7aEa2a8bEa2bFa0a.j0a7aFa7aEb0aEc2aFa0a.h0b.b0a7b8aEd2aFa0a.h0aFb0b.a0dEd0a.i0aFbBa3a0bBc0d.k0a3aBj0a.k0a8a3bBa3aBf0a.l0a8b"
      "3bBd3a0a.n0c3f0a.o0a3f0a.o0a3f0a.o0a3bBd3a.p0a3aBe0a.o0a3aBe0a.p0a3aBb0c.q0a3dBa0a.r0a3cBb0b.q0a3cBa5b0a.p0b3a7bDa5a0a.o0aDa3a8a5aDa5b0a.o0aDa5a8aDa5b"
      "0a.o0aFaDc5a0b.p0b5c0a.o" },
    { 24, 37, 0, -7,
      ".l0a4a.v0a4a.u0aFb0a.u0b.u0a7b0a.t0aEa8a0a.q0dEa8a0a.p0aFb0aFaEaFb0b.m0aFa2c0aEaFc0a.l0aFa2b8a2a0bFc0a.l0aFa2a8a2a8a0a3aBaFa0b.k0aFa2b8aEb0aBb0aFa7a0a"
      ".j0aFa2b8b0a3aBb0aFa0a.k0aFa2bEa8a0a3aBa3aFc0a.k0aFa2aEa0a3c0a7aFa7a0a.l0aFa2a0a3aBa3a0a7b0a.b0a.k0b3c0a7a0b.a0bFa0a.k0a3aBa3a0a3aBa0b7a0aFa0a.k0a3aBb"
      "3aBa0a.c0aFa0a.k0a3bBa3aBb.d0a.l0a3bBc3a.q0a3bBc3a.q0a3cBc.r0a3cBa3a0a.q0a3cBc0a.p0a3dBc0a.p0a3dBb0a.q0b3cBb0a.r0a3cBa0a.r0a3cBa0a.p0c3bBa3a0a.o0a5b3d"
      "0a.p0a5aDa7b3a0b.p0a5bDa5a8a3aDa0a.p0a5bDa8a5aDa0a.q0b5aDcFa0a.r0a5c0a.e" },
    { 24, 32, 0, 3,
      ".g0f.q0aAbFd0a.e0a.i0a2eFc0a.c0aFa0a.h0a8cEa2bFb2a0a.b0aFa0a.g0a8a2aEa8aEb2aFb2a0a.b0aFa0a.g0a8a2a8aEc2aFb2a0a.c0a.h0a8cEa0a7d0a.m0aEc0aFa1aFb1a.n0aEa"
      "0aEa0aFb7bFa0a.n0aEa0a7aFd0b.o0c7d0aBb.n0a3c8cBc.m0a3aBi.m0aBb3bBf.m0aBb3a0a3aBe0a.l0a3aBa3a0a3bBc3aBa0a.k0a3aBa3a0b3dBc0a.j0a3aBb0c3cBc0a.k0aBb0a.a0b"
      "3cBc0a.j0a3aBa0a.c0a8a3bBb0a.j0a3aBa0a.d0a8a3c0a.j0a3aFa7a0a.a0b8a3c0a.l0aFb0b5b3d0a.k0aFa7bFa0a5aDa7b3a0b.k0aFa7b0b5bDa5a8a3aDa0a.k0a7b0a.a0a5bDa8a5a"
      "Da0a.k0a7b0a.b0b5aDbFaDa.k0a7b0a.d0a5c0a.l0b.f0c.l0aFb0a.u0a4a.v0a4a.n" },
    { 24, 30, 8, 4,
      ".d0a.h0d.j0aFa0a.e0b8b2b0a.i0aFb0a.c0aEa8a2aEb2aFa0a.h0aFb.c0aEc8aEa8a2bFa0a.h0aFa.cEd8c2bFaAa0a.g0a3aBa.bEb0aEe2aFb0a.h0aBb0b7a0aEa0aEb2aAaFa2a0a.h0a"
      "3aBb0a1aFaEd2aFb2a0a.i0a3aBb0aFb6c2aFaAa2a0a.j0aBc0a7b8b6b2a0a.k0a3aBc3a7a0a8b0b.m0a3aBd3b7a0a.n0a3bBf0a.n0a3bBc8a3aBa0a.m0b3bBb8b3aBa0a.k0bBb3b8d3b0a"
      ".j0aBe3c0a3b0a.j0a3aBc3d0b3b0a.j0a3aBc3a0c.a0a3b0a.k0a3aBb0c.a0a8a0c.k0a3bBc0c7a0b.m0a3d5b0a7c0a.l0b3a7bDa5a0a7aFa7a0a.k0aDa3a8a5aDa5b0a8a0b.l0aDa5a8a"
      "Da5b0aEa8a0a.mFaDc5a0cEa7a0a.m0a5c0a.c0b.o0c.c0aFb0a.u4a0a.v4a0a.j" },
    { 32, 29, -8, 1,
      ".t0a.f0a.w0aFa.fFa0a.u0aFa2a.fEaFa0a.t0a2aEa.f2bFa0a.s0a8a0a.fEa2aFa0a.t0a7a.f2bFa0a.s0aFa1a.fEa2aFa0a.l0a.g0aFa.fEa2aFa0a.g0a.a0c7a0a.f0aFa0aFaBc0d.f"
      "0bFa0aEb7c0a.d0b7a0aFaBf0a.f4b7a0a7a0bFa7b0d8a3a0c3aBf0a.g0a.a0c8aFbBg.b0a3aBe0a.l0aFb8aBb3d.c0b3bBb0a.m0i.d0a3aBd0a.x0a3dBb0a.w0a3aBf0a.v0a3aBe3aBa0a"
      ".u0a3aBd3c0a.u0a3bBc3a8a0b.v0a3e8a0a.y0a3cBa0b.z0a3cBb0b.y0a3d5b0a.y0a3a7bDa5a0a.w0aDa3a8a5aDa5b0a.w0aDa5a8aDa5b0a.w0aFaDc5a0b.x0b5c0a.z.b0c.f" },
    { 32, 31, 0, 0,
      ".i0f.y0aFf0a.w0aFa2fFa0a.u0aFa2a8a2bEc2aFa0a.s0aFa2a8a2aEa8a2aEc2a0a.s0aFa2a8a2aEe0a8a0a.s0aFa2a8a2a8a2bEa0a7a0a.t0aFa2aEa8a2bEa7aFa1aFa0a.s0aFa2aEb0a"
      "Eb7aFb0a.g0a.m0aFa2aEd7aFb0a.f0a7a0c.a0a.h0h7b0g7cEb0aFa0b.e0a3bBnFc0b7a0a7a4b.e0a3aBk3dFb8a0c.a0a.f0a3bBb8aBa3h0b7c0a.k0a3bBb3a8b0g.b0c.k0a3h0a.v0a3f"
      "8a0a.w0a3d8b0b.w0a3cBd3a0a.w0a3dBd0a.w0b3cBd0a.x0a3cBc0a.y0a3cBb0a.x0a3e0a.w0b3e0a.w0a5b3d0a.x0a5aDa7b3a0a.y0a5bDa5a8a3aDa.y0a5bDa8a5aDa0a.y0b5aDcFa0a"
      ".z0a5c0b.r" },
    { 24, 32, 0, 0,
      ".k0f.q0aEa2aFb2aEa0a.o0aEb2aFb2aEb0a.m0aEb2aFb2aEd0a.l0aEb2aFb2aEb2a8a0a.l0aEb2aFb2aEb2a8a0a.l0aEb2aFb2aEb2a8a0a.l0aEb2aFb2aEb2a8a0a.l0aEb2aFb2aEc2a0a"
      ".l0bEb2aFb2aEb0b.m0b6a2a7b2a6a0b.o0h.p0aBf3a0a.n0a3aBg0a.n0a3bBg0a.m0a8a3aBd8aBb0a.m0a8a3aBd8a3aBb0a.m0a3bBc3bBb0a.m0a3bBc0a3bBa0a.m0a3aBe0a3aBa0a.l0a"
      "3aBf0a7b0a.l0a3aBf0c.m0a3aBc3aBc0a.n0a3aBb3cBb0a.n0a3d0a3c0a.n0a3bBb0a3c0a.o0a3bBb5c0a.n0b3d5a8b0a.m0aDa0a3d0a.q0a3bDc0a.q0aDb5d0a.p0a5b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0aEa8a7b8aEa0a.o0aEa6a2aFb2a6aEa0a.m0aEa6aEb2aFb2a6aEa0a.l0a8a2aEb2aFb2aEa6a0a.l0a8a2aEb2aFb2aEb0a.l0a8a2a6aEa2aFb2aEa6a0a.l0b8aEa6a2a7aFa2a6aEa"
      "0a.l0a8aEa6aEa8a7b2aEa6a0a.l0b6aEa8a7b8aEa6a0b.m0b6a8a7b8a6a0b.o0h.o0a3bBa3aBa3aBa0a.o0aBa3bBc3b0a.m0aBb3cBa3aBa3a0a.m0aBb8a3aBa3aBa3a8a0a.l0a8aBa3a0a"
      "3bBa3b0b.l0a3c0a3e0a.m0a3b8a0a3e0b.l0aFb0a3bBc3a0a3a0a.k0aFb0a3aBe3b0a.l0c3bBd3aFa0a.m0a3dBd0a.n0a3eBc0a.n0a3c0a3bBa3a0a.n0a3c0a3d0a.n0a5c3bBb0a.o0a8b"
      "5a3aBc0b.q0a3d0aDa0a.p0aDc3aDa0a.p0a5dDb0a.q0d5b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0a6a8a7b8a6a0a.o0a6b8a7b8a6b0a.m0a6b8a7aFa8a6aEa6b0a.l0a6aEa2aFb2aEa6a2a0b.l0aEa6a8aFb2a6aEa2a0b.l0a6aEa8a7aFa2aEa6a2a0b.l0a6b8a7b2a6aEa8a0b.l0a"
      "6b8a7b8aEa6b8a0a.l0b6b8a7b8a6b0b.m0b6a8a7b8a6a0b.o0h.p0a8a3e8a0a.n0a8a3a8a3e0a.n0a3a8a3a8a3e0a.m0a8a3a8a3c8a3b0a.m0b8a3a8a3b0a8a3b0a.m0a8b3a8a3a0a3a8a"
      "3a0a.m0a3b8a3a8a0a8a3b0a.m0a3aBa3aBa3b0a7b0a.l0a3aBa3aBa3aBa3a0a7b0a.l0a3bBa3aBa3b0c.m0a3cBa3b0a3a0a.n0a3bBa3b0a3a0b.n0a3d0a3a0a3a0a.n0a3d0b3a0b.o0a3a"
      "Ba3b5c0a.n0b3bBa3a5a8b0a.m0aDa5a3d0a.q0a5a3aDc0a.q0aDb5d0a.p0a5b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0c8b0c.o0b8a0a7a8a0a8a0b.m0b8a0a8b7b8b0b.l0b8a6a0a8a7b8a0a8a0a.l0b8a0a6a8a7b8a6a0b.l0b8a6a0a8a7b8a0a6a0a.l0b8a0a6a8a7b8a6a0b.l0a8a0a6a0a8a7b0b6a"
      "0a.l0b8a0b8b0b8a0b.m0b8a0a8b0a8a0b.o0h.o0a8a3a8a3a8a3a8a0a.o0a3a8a3a8a3a8c0a.m0a3a8a3a8a3a8a3a8b0a.m0a8a3a8a3a8a3a8c0a.l0a8a3a8a0a8a3a8c0b.l0a3a8a3a0a"
      "3a8d0a.m0a8a3a8a0a8e0b.l0a7b0c8a0a8a0b7a0a.k0a7b0b3a0a3a0a3a0a7a0a.l0c8a0a3a0a3a0a8a0a.n0a8a0a3a0a3a0a3a8a0a.n0f3a8b0a.n0a8a0a8a0a3a0a3a8a0a.n0f3b8a0a"
      ".n0a5a0a5a3a8a3a8a0a.o0a8b5a8a3a8a0c.q0b8a0a8a0a5a0a.p0a5a0a5a8a5a0a.p0a8d5b0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0c8b0c.o0b8a0a8b0a8a0b.m0b8a0a8b0a8a0a8a0b.l0a8a0b8b0b8b0b.l0b8a0a8b0a8a0a8a0b.l0a8a0b8b0b8b0b.l0b8a0a8b0a8a0a8a0b.l0a8a0b8b0b8a0a8a0a.l0b8a0b8b"
      "0b8a0b.m0b8a0d8a0b.o0h.p0b8f0a.n0b8a0a8e0a.n0a8a0a8a0a8e0a.m0b8a0a8a0a8d0a.m0c8a0a8b0a8c0a.m0a8a0a8a0a8a0a8b3a0a.m0a3a8a0a8b0a8a3a8a0a.m0b3a0a3a0c8a7a"
      "0a.l0b3a0a8a0d7a8a0a.l0a8a0i.m0b8a0a3a0e.n0c3a0f.n0b3a0a3a0a3a0c.n0a8a0h.o0a8a0a3a8a0d.o0b3a0a3a0d.n0a5a0b8a0b.q0c5a0a5a0a.r0a5a0a8a0a8a0a.q0a8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFb0a.m8aFb0a.j0cFaBa0a.jFb0f.h8aFb0a2aFc0a.g0aFb0aEa2cFa0a.f0a3aBa0aEd2aFa0a.e0a3aBa0aEa8bEa2aFa0a.e0a3aBa0a8aEb8a2aFa0a.e0a3aBa0a8bEa8a2aFa0a.e"
      "0a3aBa0a8b2a8a2aFa0a.e0a3aBa0a2dFa0a.f0a3aBa0a2aAaFb0a.g0a3aBa3a0d.i0a3bBd0a.h0a3bBd0a.h0a3cBc0a.h0a3cBc0a.h0a3cBc0a.i0a3aBd0a.i0a3aBe0a.h0a3aBe0a.h0a"
      "3aBc3aBa0a.h0a3aBc0a3a0b.g0a3aBc0aBb5a0a.f0a3aBc0a3aDa5a0a.f0a3bBb0a3aDa5a0a.g0a3aBc0a5a0a.h0a3bBc0a.j0a3aBb3a0a.k0a3c5a0a.h0bDa3aDb5a0a.g0aDa0aDc5a0a"
      ".i0aDaFaDa5a0a.k0a5b0a.m0b.e" },
    { 16, 37, 0, 0,
      ".l0d.k0aFc0a.k0aFb0a.l0b8a.g0fFb0a.f0aFc2a0aFc0a.e0aFa2cEa0aFa0b.e0aFa2aEd0a8a0a.f0aFa2aEdAa8a0b.e0aFa2a8aEa8b0a8a3a0a.e0aFa2a8aEb8a0a3b0a.e0aFa2a8d0a"
      "3b0a.f0aFa2c0a3c0a.g0aFbAa0a3c0a.h0d3b8a0a.h0a8b3c8a0a.h0a8b3d0a.h0a8a3e0a.h0a8a3e0a.i8a3d0a.i0a8a3cBa3a0a.h0a8a3cBa3a0a.f0c8a3bBb3a0a.d0b8b0a8a3bBb3a"
      "0a.c0a5aDa8a3b0a3bBb3a0a.c0a5aDa3c0a3bBb3a0a.c0a5aDb3a0b3aBb3a0a.d0a5aFa0d3aBb3a0a.e0bDa0b8a3aBa3a0a.h0a.a0a3aBb3a0a.i0a8a3aBa3a0a.i0a5aDa8a3b0b.h0a5a"
      "Db5aDa0aDa0a.h0a5aDb5aDb0a.i0a5b7a5a0a.k0a5b0a.m0b.g" },
    { 24, 18, 0, 0,
      ".a0k.l0a7aFbBb0a2e0a.k0aFc3a0aFf2a0a.k0bFa0cFf2a0b.k0a.aFb0a2dFb0a3a0a.l8aFbEd2aFa0aBa0a.l0aFb8cEa2aFa0aBa0a.l0a7aBa0aEb8a2aFa0a3aDa0a.k0a3aBb0a2bFa0a"
      "Ba3a5a0a.l0a3aBa0d3aBa5b0a.l0a3aBb3aBd0f.i0a3bBf0bDa5c0a.i0a3aBa0a3aBa3aBcDa5c0a.j0b3cBa3aBb3aDa5b0a.k0a3bBe3bDa5a0a.l0a3bBc3a0aDa0b.n0a3c0b.a0a.q0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0aBhDa5b0a.j0g3cDa5c0a.h0aAaEa2c0aBa0a3a8aDa5c0a.g0aAaEa2aFd0aBa0cDa5b0a.g0aEa2aFb2d0aBa0aDa0c.g0aEa2aFb2aEa2bEaAa0c.j0aEa2aFa2aEa2a8aEbAa0aBa0a"
      ".j0a2aFb2aAa8aEa8aEaAa0aBa0b.h0aFa0aFaAbEa8aEb8a0aBb3a5a0a.g0aFb0a2aEc8c0aBd5a0a.g0bFa0a2aAc8a0a3aBa3aBbDa0a.i0a.a0e3cDa3aDa5a0a.k8aFcBb3a0a3aDb5a0a.k"
      "0b7c3a0a.a0a5b0a.n0d.c0b.h" },
    { 24, 21, 0, 3,
      ".n0f.q0aEb2aFaAb0a.o0aEb2aFc2b0a.m0aEb2aFc2aEb2a0a.k0bEb2aFb2aEb8a2a0a.j0b8a7a8a2aFb2aEa8aEa8a0a.h0bBa0a8a1a7a8aFa2aEd8a0a.g0a3aBa3b8a3a7c8aEb8b0a.g0a"
      "3aBa3b8a3a8aFa7a1aFa7aEa2a0a.g0a7aFaBa3a0b8a3a8a3c0d.g0aFc0d8c3aBc3a0a.g0aFb0a.a0b3b8a3a8a3aBc0a.h0b.c0a3b0a8a3a0a3aBb0a.m0a3c0c3aBb0a.n0c.b0a3aBb0a.s"
      "0a3aBb0a.s0a3aBb0a.s0aFaBa0a.s0aFc0a.t0aFb0a.u0b.e" },
    { 16, 27, 0, 5,
      ".d0f.i0aEa2aFb2aEa0a.g0aEb2aFb2aEb0a.e0aEc2aFb2aEc0a.d0a2aEb2aFb2aEb2a0a.d0aEb7fEb0a.d0a2aEaFa1aFb1aFaEa2a0a.d0a2aEaFb7bFbEa2a0a.d0aEbFfEb0a.e0a8a7aFd"
      "7a8a0a.f0b8a7d8a0a.f0aBb3b8c3b0b.c0a3aBk0a.b0a3aBc0aBd3aBc0a.a0a3a0a3a0a3cBb0a3aBaFa0a.a0b3a0c8b3b0b7aFb0a.a0a7aFc0a3a8a3a0a.a0a7aFa0a.a0aFc0a3a8c0bFb"
      "7a0a.b0c3aBa0a3b0a.a0aFa7a0a.b0a3aBc0a3b0a.b0b.c0a3aBc0a3b0a.f0a3aBb3aDa0c.f0aDaBcDa0b.i0aDc5aDa0a.i0aDaFaDb5a0a.i0a5d0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0eBfFc0a.h0a2e3aBa3cFc7a0a.g0aAaFe2a3a0cFa0c.g0aAaFg0b.b0a.j0aFa2f7a0b.m0a2aEe0aFb0a.m0aAaEb8b0aFc0a.m0aAaEa8aEb0bFa0a.o0aAaEa8b3a8a0b.p0d3a0aBa"
      "0a.m0a.a0a8a3dBa0a.m0a5a0b8a3cBb0a.l0a5aDb0a3b0b8a0a.m0a5aDa3b0a3a8b0b.n0a5aDa3a0a3c8a0a.p0b3d0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a5aDb3a0d.o0e3aBc0a.l0b2cEaAa0dBa0a.j0aAbFc2aEaAa0a3aBa0b.i0a2eFb2aEb0aBa0b.i0a2aEa2bEa2aFb2aEa0aBa0b.i0aEa2a8b2aEa2aFa2aEa0aFb0a.h0bEa8bEa8aAa"
      "2aFb2a0aFb0a.g0a5a0a2a8aEdAbFa0aFa0a7a0a.f0a5aDa0b8aEa8aEc2aFa0b.a0b.f0a5aDa0a3a0a8bEc2a0a.k0a5b0a3aBa0f.l0a5aDaFa3bBb3aFa8a0a.m0a5b0a3b0a7a0b.o0h.i" },
    { 24, 21, 0, 3,
      ".d0f.q0aAbFa2aEb0a.o0a2bFc2aEb0a.m0a2aEb2aFc2aEb0a.l0a2a8aEb2aFb2aEb0b.k0a8aEa8aEa2aFb2a8a7a8a0b.j0a8aEd2aFa8a7a1a8a0aBa0b.i0a8bEb8a7c3a8a3bBb0a.i0a2a"
      "Ea7aFa1a7aFa3aBa3cBb0a.h0d3dBb0b3bFa7a0a.g0a3aBc3d0dFc0a.g0aBc3f0b.a0aFb0a.g0a3aBb0a3b0a3b0a.c0b.h0a3aBb0c3c0a.m0a3aBb0a.b0c.n0a3bBa0a.s0a8a3aBa0a.t0a"
      "3aFa0a.t0aFc0a.s0aFb0a.u0b.q" },
    { 16, 27, 0, 5,
      ".f0f.i0aEa2aFb2aEa0a.g0aEb2aFb2aEb0a.e0aEc2aFb2aEc0a.d0a2aEb2aFb2aEb2a0a.d0aEb7fEb0a.d0a2aEaFa1aFb1aFaEa2a0a.d0a2aEaFb7bFbEa2a0a.d0aEbFfEb0a.e0a8a7aFd"
      "7a8a0a.g0a8a7d8a0b.e0b3b8c3bBb0a.c0a3aBk0a.a0a3aBg0aBa3aBb0a.a0a3aBa3a0aBb3c0a8a3aBa0b3aBb0b3b8b0b3aBb0b8a3a0a.a0a3a8a3a0aFc3a0a.a0a7aFb0b8c3a0aFc0a.a"
      "0a7aFa0c3b0a3b0c.c0b.a0a3eBc0a.f0a3c0a3aBc0a.g0eDaBa3aDa0a.j0aDb0aDa0a.i0aDa5aDb5a.j0aDcFaDa0a.i0a5e0a.j0e.b" },
    { 24, 29, 0, 3,
      ".j0f.q0aFf0a.o0a2fFb0a.m0a2a8a2bEb2bFa2a0a.k0a2a8a2aEa8a2aEb2aFa2a0c.i0a2a8a2aEe0a8b0a7a0a.i0a2a8a2a8a2bEa0a7b0aFb0a.i0a2aEa8a2bEa7aFa1a7aFa0bFa.i0a2a"
      "Eb0aEb7aFbBaFa0c.j0a2aEdFaBb3b7a0b.k0a3aBd3c0b7a0a.k0a3aBb8a3b0b.a0a7a0a.k0a3c8b0a.c0a7a0a.k0a3dBb0a.b0a7a0a.k0a3bBc0a.c0a7a0a.k0a3e0c.a0a7a0a.l0a3aBf"
      "0b7a0a.l0a8a3dBc0a7a0a.m0a8b0a3bBb0a7a0a.n0c8a3aBb0a7a0a.p0a8a3aBb0a7a0a.p0a7a3bDa0a7a0a.p0aDa7bDb7a0a.p0a5aDb5aDaFa0a.q0a5dDa0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".i0f.q0aFf0a.o0a2fFb0a.m0a2a8a2bEb2bFa2a0a.k0a2a8a2aEa8a2aEb2aFa2a0d.h0a2a8a2aEe0a8b.a0a7a0a.h0a2a8a2a8a2bEa0a7b0a.aFb0a.h0a2aEa8a2bEa7aFa1aFa7aFa0bFa"
      ".h0a2aEb0aEb7aFcBb0c.i0a2aEd7aFaBc3a7a0b.j0eBc3b0b7a0a.k0a8a3aBb3b0b.a0a7a0a.l0a3d0b.b0a7a0a.l0a8a3b8a3a0d7a0a.l0a8a3b8bBc0a7a0a.l0a8a3bBf0b.m0a3aBb3a"
      "8a3aBb0b.m0a3c8a0a3aBb0b.n0a8b0a8a3c7a0a.o0c8a3aDa0a7a0a.p0a8a7cDa7a0a.p0aDeFa0a.p0a5f0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".h0f.q0aFf0a.o0aFb2f0a.m0a2aFa2bEa2a8a2c0a.j0c2aFa2aEb8a2aEa8a2b0a.i0a7a0a8b0aEb8a2aEc2a0a.i0aFb0a7b0aEa8a2a8a2c0a.iFa0bBa7a1aFa7aEa8a2bEa2a0a.i0cBcFa"
      "7aEb0aEb2a0a.i0b3cBcEd2a0a.j0a7a0b3cBe0a.k0a7a0a.a0b3b8aBc0a.k0a7a0a.c0a8b3aBb0a.k0a7a0a.b0a3dBb0a.k0a7a0a.c0a3bBc0a.k0a7a0a.a0b3cBb3a0a.k0a7a0b3bBe0a"
      ".l0a7a0a3bBc3aBb0a.l0a7a0a3aBc3c0a.m0a7a0a3aBb3a0c.n0a7a0a3aBb3a0a.p0a7a0a3aDb3a0a.p0aDa0a5aDa3b0a.p0aFaDe0a.p0a5e0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".i0f.q0aFf0a.o0aFb2f0a.m0a2aFa2bEa2a8a2c0a.i0d2aFa2aEb8a2aEa8a2b0a.h0a7a0a.a8b0aEb8a2aEc2a0a.h0aFb.a0a7b0aEa8a2a8a2c0a.hFa0bFa7aFa1aFa7aEa8a2bEa2a0a.h"
      "0cBbFc7aEb0aEb2a0a.h0b3bBd7aEd2a0a.i0a7a0b3bBc0e.j0a7a0a.a0b8a3aBc3a0a.k0a7a0a.b0b3bBb0a.l0a7a0d3a8a3aBb0a.l0a7a0a3aBb8bBc0a.l0b3aBe3aBa3a0a.l0b3aBb3b"
      "Bb3a0a.m0b3aBb0a3aBc0a.m0a7a3aBb3a0a3b0a.n0a7a0a3aBa7a0c.o0aDa0a5aDb3a0a.p0aFaDe0a.p0a5e0b.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".k0f.q0aFf0a.o0a2gFa0a.m0a2aEb2a8a2dFa0a.l0aEc8a2aEa8a2bFa2a0a.k0a8aEb8a2aEc2aFa2a0a.l0bEa8a2a8a2cFa2a0a.k0bFa7aEa8a2bEa2aFa2a0a.a0b.i0aFa7aEb0aEb2aFa"
      "2a0b7aFa.i0a7bEd2aFa2a0aBa0a8a7a.h0kBa3a0a8b.c0eBk3a0a.a0b.b0a3dBk8a0a.e0aFa3hBg0a.f0aFa7a0e8a3bBe0a.h0b.e0a3bBe0a.o0a3cBc0a.p0a8b3c0b.p0a3bBd0a.o0a3a"
      "Bf0a.n0a3aBf8a3a0a.l0a3aBd3a8a0b3a0a.l0a3aBa3aBa3a8a0a8a3b0a.k0a3bBb3a8a0a8b3b0b.i0b3bBb8a0c8b0a3b0a.g0aDa3cBb0a.c0c5a3c0a.d0aDa0a3cBb0a.d0a5a8d5a0a.b"
      "0aDa5a0a7d0a5a0a.b0a7a8a5e0a.a0aFaDi0a.b0a5e0b.b0b5i0a.l" },
    { 24, 30, 0, 2,
      ".f0f.q0aFf0a.o0aFa2fFa0a.m0aFa2aEb2a8a2cFa0a.l0a2aEc8a2aEa8a2bFa0a.k0a8a0aEb8a2aEc2aFa0a.l0a7a0aEa8a2a8a2cFa0a.k0aFa1aFa7aEa8a2bEa2aFa0a.l0aFb7aEb0aEb"
      "2aFa0a.l0aFb7aEd2aFa0a.m0a7b0g.o0cBe0a.p0aBf0a.q0aBd0aBa0a.m0cBe0aBa0a.l0aFbBf0aBa0a.l0a7b8a3d0aBc0a.l0g3bBa0b.p0b3aBd0a.o0a3bBe3a0a.m0a3aBf0a3a0a.m0a"
      "3aBc3a8b0a3a0a.l0a3aBc3a0c3c0a.k0a3aBb3a8a0b8b3a0a3a0a.i0b3aBb8a0c8d3b0c.e0aDa3bBb8a0a.b0d5a8a3a8a5a0a.c0aDa0a3bBb8a0a.d0a5a8b5c0a.b0aDa5a0a7d0a5a0a.b"
      "0a7a8a5d0b.a0aFaDi0a.b0a5e0b.b0b5i0a.l" },
    { 32, 28, -8, 4,
      ".k0f.y0a7aFe0a.w0a7aFa2f0a.u0a2aFa2bEa2a8a2c0a.t0a2aFa2aEb8a2aEa8a2b0a.s0a8b0aEb8a2aEc2a0a.t0a7b0aEa8a2a8a2c0a.s0aFb1aFa7aEa8a2bEa2a0a.t0aFc7aEb0aEb2a"
      "0a.t0aFc7aEd2a0a.p0f7c0i.k0cBf0c7a3aBg0b.h0aFbBa8a3h8a3bBh0a.g0aFa7a8a3a0g3e0c3aBd0a.g0d.g0b3eBa0a3aBb3a0a.t0a3eBa0aBb3a0a.u0b3c0aFb3a0a.v0aBd0a7aFb0a"
      ".u0a3aBd3a0bFa0a.t0a3aBc3b8a3a0b.t0a3bBb3a8b0a3a0a3a0b.a0a.p0a3bBb3a0b8b3d0a5a0a.n0b3bBb8a0b8d3c5a0a.m0aDa0a3cBa8a0a.a0d5a8b5a0a.m0aDa0a3cBa8a0a.c0a5a"
      "8b5b0a.l0aDa5a0a7d0a5a0a.a0a7a8a5c0a.l0aFaDi0a.a0a5d0b.l0b5i0a.l" },
    { 24, 30, 0, 2,
      ".g0f.q0aAbFc7a0a.o0a2fFa7a0a.m0a2a8b2aEb2bFa2a0a.k0a2a8a2aEa8aEc2aFa2a0a.k0a2a8a2aEe0a8b0a.h0b.a0a2a8a2a8bEb0a7b0a.iFb0b2b8bEb7aFa1aFb0a.h7b0b2aEb0aEb"
      "7aFc0a.i8b0a.a0a2aEd7aFc0a.i0a3aBa0h7c0b.h0a3aBb3bBc3dBb3a0e.d0a3aBn3aBc0a.d0a3fBf3eFb0a.d0c3cBe8a0e7aFa0a.g0a3cBd0a.e0b.i0a3bBd0a.p0b3dBa0a.p0a3cBc0a"
      ".p0a3cBd0a.n0a8b3cBd0a.m0a8a0b8a3bBd0a.l0a8c0a8a3cBb0a.k0b8b3b0a8a3cBb0a.h0b8b0a3b0c8a3cBa0b.f0a8c5a0c.c0a8a3bBa3aDa0a.d0a5a8d5a0a.d0a8a3bBb0aDa0a.c0a"
      "5e8a7a0a.b0a5a0a7d0a5aDa0a.c0b5e0a.b0aDiFa0a.l0a5i0b" },
    { 24, 30, 0, 2,
      ".l0f.q0aFf0a.o0aFa2fFa0a.m0aFa2b8b2aEb2aFa0a.k0aFa2b8a2aEa8aEc2a0a.k0aFa2b8a2aEd0a8a0a.k0aFa2b8a2aEa8aEa0a7a0a.l0aFa2aEa2a0c7aFa1aFa0a.k0aFa2aEa0a7aFb"
      "0aFb0a.m0aFa0a3a8a7aFa0aFb0a.m0b3b8b0b7b0a.m0a3cBa0a3a0c.m0a3cBa0aBb0a.o0a3cBa0aBb0b.n0a3bBb0aBa0a3aFa0a.m0b3aBa0aBb0a7aFa0a.n0a3a0bBb0c.n0a3eBa0a.p0a"
      "3dBc0a.o0a8a3cBd0a.m0a8b0a3cBc0a.m0a8b0a8a3cBc0a.k0a8d0a8a3cBb0a.i0c8c3b0a8a3bBb0a.g0b8d3c0c8a3bBa0b.e0a5a8c5a0d.b0a8a3bBbDa0a.d0a5c8b5a0a.d0a8a3bBb0a"
      "Da0a.c0b5d8a7a0a.b0a5a0a7d0a5aDa0a.c0b5e0a.b0aDiFa0a.l0a5i0b" },
    { 32, 27, 0, 5,
      ".p0f.y0aFf0a.w0aFa2g0a.u0aFa2c8b2aEb2a0a.s0a2aFa2b8a2aEa8aEc0a.s0a2aFa2b8a2aEd8a0a.s0a2aFa2b8a2a8bEa0b.t0a2aFa2aEa2a8bEa7aFa0a.t0a2aFa2aEb0aEb7aFa0a.q"
      "0e2aFa2aEd7b0a.o0bBb3aBa3cBe3b0c.l0aBb3b8a3cBk0e.g0a3c8a3cBc3iBcFb0a.g0d3g0f3d8aFb0a.j0a3f8a0a.e0e7aFa0a.i0a3f8a0a.k0b.j0a8a3bBd0a.v0a8b0a3cBc0a.u0a8b"
      "0a8a3dBb0a.o0a.a0c8d0a8b3bBc0a.m0a5a0a8d3d0a8a0a3bBb0a.m0a5b8b3b0a3a8a0a.a0a8a3bBb0a.m0a5b8a5a0b.a0b.b0a3cBa0aDa0a.l0a5b8b5a0a.d0b3bBb0aDa0a.m0a5c8a7a"
      "0a.b0a5a0a7d0a5aDa0a.l0b5d0a.b0aDiFa0a.t0a5i0b.h" },
    { 24, 32, 0, 0,
      ".k0g.p0aFg0a.n0aFa2c8a2cFa0a.a0a.j0aFa2aEb8a2aEa8a2bFa0aFa0a.i0a8a0aEb8a2aEc2aFa0a7a0a.j0a7a0aEa8a2a8a2cFa0a3a0a.i0aFa1aFa7aEa8a2bEa2aFa0a3a0a.j0aFb7a"
      "Eb0aEb2aFa0a3a0a.j0aFb7aEd2aFa0aBa0a.k0a8b7a0f3aBa0a.l0a8aFa7b3b8a3b0a.m0a3b8aBd0b.n0a3b8aBd0a.n0a3b8cBb0a.n0b3a8aBe0a.m0aFcBd3a8a0a.m0aFc0f.o0c3dBb0a"
      ".m0a3hBb0a.k0a3iBb0a.k0a3dBa0a3dBa0a.k0a3cBa0b3dBb0a.j0a3cBa0a.a0a3dBa0b.j0a3b8aDa0a.a0a3cBbDa0a.i0a8cDa5a0a.a0a3cBaDa5a0a.i0aDa5aDa5a0a.a0a3b8bDa5a0a"
      ".h0aDc8a5a0a.b0a8cDa5a0a.g0aDa5aDa5aDa5a0a.b0aDc5b0a.h0bDb5a0a.b0aDa5aDa5aDa0a.j0aFa5a0a.cDa0aDc5aDa0a.j0b.d0b5aFa5a0b.s0c.d" },
    { 24, 31, 0, 1,
      ".g0g.p0aFg0a.n0aFb2aEa2a8a2c0a.l0a2aFa2aEb8a2aEa8a2b0a.k0a8b0aEb8a2aEc2a0a.l0a7b0aEa8a2a8a2c0a.k0aFb1aFa7aEa8a2bEa2a0a.l0aFc7aEb0aEb2a0a.l0aFc7aEd2a0a"
      ".m0a7c0g.l0c8aFa7b3aBd0c.g0bBc0a3dBg0c.c0aBb3c0a3dBc3aBbFcBa0a.a0aBa3c0c3cBd0c7bFb0a.a0aFb0b.c0a3cBb3a8a0a.a0bFb0a.a0a7a0a.e0a3e0b.d0b.b0b.f0a3eBb0a.o"
      "0a3eBc0b.l0a3cBa8a3bBd0b.j0a3cBa8b3bBdDa0a.i0a3dBa0a8a3d8aDa5a0a.h0a3d0c8a3b8b5b0a.h0a3d0a.b0b8c5b0a.i0a3b8aDa0a.c0a5e0a.h0a8cDa5a0a.b0aDa5aDa5aDa0a.i"
      "0aDa5aDa5a0a.a0aDa0aDc5aDa.h0aDc8a5a0a.b0b5aFa5a0b.g0aDa5aDa5aDa5a0a.d0c.j0bDb5a0a.s0aFa5a0a.u0b.l" },
    { 24, 32, 0, 0,
      ".f0g.p0a7aFf0a.n0a7a2fFb0a.i0d2b8a2bEc2aFa2a0a.h0aFb0a2a8a2aEa8a2aEb0a8b0a.h0aFb0a2a8a2aEd0a7b0a.i0aFb0a2a8a2a8a2b7aFa1aFb0a.h0aBb0a2aEa8a2bEa7aFc0g.c"
      "0aBb0bEb0aEb7aFc0aBcFc0a.b0aBb0b2aEd0a7c0a3cFa7aFb0a.a0a3aBb3a0e7aFa8a3a0gFa0a.a0a3bBgFaBb3a0a.f0a.c0a3bBi3a0a.k0b3cBg0a.m0b3bBf0a.o0a3cBd0a.p0a7aFa3d"
      "Ba0a.o0a8aBg0a.m0a3aBh0a.m0aBd3bBd0a.k0a3aBc3a0a3bBc0a.k0a3aBb3b0b3aBc0a.i0b3e0a.a0a3d0a.h0aDa8a3d0a.a0aDa8a3b0a.h0a5aDa8a3c0a.a0a5aDa8c0a.h0a5aDa8b3a"
      "0a.b0a5aDa5aDa0a.i0a5aDa8b0a.c0a5a8aDc0a.h0a5bDc0a.b0a5aDa5aDa5aDa0a.h0aDa5aDa5aDa0a.b0a5aDb0b.h0aDa5aDc0aDa.c0a5aFa0a.j0b5aFa5a0b.d0b.m0c.q" },
    { 32, 30, 0, 2,
      ".l0g.x0aFfAa0a.v0aFa2h0a.t0a7a2b8a2bEd2a0a.s0aFa2a8a2aEa8a2aEb0a8a0a.s0aFa2a8a2aEd0a7a0a.t0aFa2a8a2a8a2b7aFa1aFa0a.s0aFa2aEa8a2bEa7aFb0a.s0cFaEb0aEb7a"
      "Fb0a.r0a3d2aEd0a7b0a.q0a3c8a3b0dBa0l.i0a3a8a3bBoFc0a.i0b3aBb8aBa3cBf3cFb0a.j0a8a3aBc8a0c3f0e.k0a3bBd3a0a.a0f.o0a3aBb3dBb0a.s0b3aBj0a.p0b3bBf0a3aBd0a.n"
      "0aDa8a3bBd0c3bBc0a.m0a5aDa8a3cBa0b.c0a3cBb0a.l0a5aDa8b3b0a.f0a3bBb0a.l0a5aDa8b0b.h0a3bBb0a.k0a5bDc0a.i0a3a8a3a0a.k0aDa5aDa5aDa0a.h0a5a3a8b0a.j0aDa5aDc"
      "0aDa0a.g0a5aDa5aDa0a.a0a.i0b5aFa5a0b.i0a8aDc0aDa0a.j0c.k0a5aDa5aDa5a0a.z0a5aDb0a.z.b0a5aFa0a.z.c0b.j" },
    { 24, 34, 0, 0,
      ".f0b.u0a7aFa0a.b0f.l0aFa0b.a0aEa2aFb2aEa0a.k0aFb0bEb2aFb2aEb0a.j0a7aFa0bEb2aFb2aEb0a.j0d2aEb2aAb2aEb2a0a.i0a3aBa0a2aEb8aAb8aEb2a0a.i0a3aBa0a2aEa7fEa2a"
      "0a.i0a3aBa0aEbFa1aFb1aFaEb0a.j0aBb0aEaFb7bFbEa0b.j0a3aBa0a7aFf0b.l0a3b0a7aFd7a0a.n0a3aBb8b7a3b0a.n0a3aBh0b.l0a3aBj0a.k0a3bBe3bBc0a.k0a3aBd3b0a3bBb0a.j"
      "0a3bBc3a0a.a0a8a3aBa0a.j0a3bBc3a0a.a0a7aFbBa0a.i0a3bBc8a0a.b0bFb0a.h0a3bBf0a.b0a7aFa0a.h0a3bBb3bBc0a.b0b.h0a3bBb3a0a3aBd0a.k0a3bBb0a.a0a3aBc0a.k0a3aBc"
      "0a.b0a3aBc0a.j0a3aBb3a0a.b0a3aBc0a.j0a3aBb3a0a.c0a3bBa0b.i0a3aBb0a.d0a5aDd0a.h0a3c0a.d0a5bDa5a0a.h0a5bDc0b.c0a5aDb0a.h0aDb5aDa5aDb0a.c0a5aFa.j0a5aDc0b"
      ".r0a5aFa5a0a.t0c.l" },
    { 32, 29, 0, 2,
      ".l0f.y0aEa2aFb2aEa0a.w0aEb2aFb2aEb0a.v0aEb2aFb2aEb0a.u0a2aEb2aAb2aEb2a0a.t0a2aEb8aAb8aEb2a0a.t0a2aEa7fEa2a0a.t0aEbFa1aFb1aFaEb0g.o0aEaFb7bFbEa0b3aBb3a"
      "Fb0a.n0a7aFf0aBc3b0a7bFa0a.n0a7aFd7aBa3d0eFa0a.l0a3j0b.e0a.m0a3aBd3d0a.u0a3aBe3c0a.u0a3aBb3aBc3b0a.u0a3aBb3bBa8b3aBa0a.u3aBa3a0aBf3a0a.t0a3aBa0aBb3aBc"
      "3a0a.t0a3a0b3dBc3a0a.r0a3a8aFb0c3bBc0a.r0a3a0a7aFa7a0d3bBb0a.q0a3a0a7a0c.b0a3cBa5a0a.p0a3aBa0b.e0aDd0a.o0b3aBb0a.e0a5aDa5b0a.n0a5bDc0a.e0a5aDc0a.n0aDb"
      "5aDa5aDa0a.d0b5aFa0a.p0a5aDc0a.f0c.r0a5aFa5a0a.z.b0c.r" },
    { 24, 32, 8, 0,
      ".j0f.q0aFf0a.o0aFa2fFa0a.b0c.h0aFa2aEb2a8a2bEaFa0bFb0b.g0a2aEc8a2aEa8a2bFa0aFc0a.g0a8a0aEb8a2aEc2aFa0a8aBaFa0a.h0a7a0aEa8a2a8a2cFa0aBb0b.g0aFa1aFa7aEa"
      "8a2bEa2aFa0aBb0a.i0aFb7aEb0aEb2aFaBc0a.d0b.c0aFb7aEd2aFa0aBb0a.d0aFaBa0b.a0a7b0gBc0a.d0aFa3aBb0cBi0b.f0a3aBn0a.g0a3bBj3a0b.i0a3fBd3a0a.l0c3bBd3a0a.n0a"
      "3g0a.n0a3e8a3a0a.n0a3g0a.n0a3gBa0a.n0a3f0b.n0a3e8a0a.p0a3cBb0a.r0a3bBb0a.s0a3bBb0b.q0a3cBa5b0a.q0a3a7bDa5a0a.o0aDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc"
      "5a0b.p0b5c0a.t0c.q" },
    { 24, 31, 0, 1,
      ".l0a.f0a.o0aFa.fFa0a.m0aFa2a.fEaFa0a.l0a2aEa.f2bFa0a.k0a8a0a.fEa2aFa0a.l0a7a.f2bFa0a.k0aFa1a.fEa2aFa0a.l0aFa.fEa2aFa0a.l0aFa.f2aFa0a.m0a7a0aFaBc0c.h0a"
      ".d0dFaBf0a.d0cFa0d8a3aBa0b3aBf0a.b0aFdBg.b0a3aBe0a.c0aFc8aBb3d.c0b3bBb0a.d0j.d0a3aBd0a.p0a3dBb0a.o0a3aBf0a.n0a3aBe3aBa0a.m0a3aBd3c0a.m0a3bBc3a8a0b.n0a"
      "3e8a0a.p0a3d0b.r0a3cBa0b.r0a3cBb0b.q0a3d5b0a.q0a3a7bDa5a0a.o0aDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc5a0b.p0b5c0a.t0c.f" },
    { 32, 32, -8, 0,
      ".p0f.y0aFf0a.w0a2fFb0a.u0a2a8a2bEb2bFa2a0a.s0a2a8a2aEa8a2aEb2aFa2a0a.b0a.k0b.c0a2a8a2aEe0a8b0a.a0aFa0a.i0aFb0a.b0a2a8a2a8a2bEa0a7b0a.b0aFa0a.i0aFb0a.b"
      "0a2aEa8a2bEa7aFa1aFb0a.a0aFa0a.i0aFb0a.b0a2aEb0aEb7aFc0a.c0a.j0a3aBb0a.b0a2aEd7aFc0a.o0a3aBb0i7c0a.o0a3aBg3d0c.q0a3aBh3cBb.r0a3bBl.r0b3dBh.t0c3bBg.w0b"
      "3cBc3aBa0a.w0a8a3dBb0a.x0a3cBd0a.w0a3dBd0a.w0b3cBc0a.y0a8a3bBc0a.y0a3dBa0a.y0a3d0a.x0b3d0a.x0a5b3d0a.x0a5aDa7b3a0a.y0a5bDa5a8a3aDa.y0a5bDa8a5aDa0a.y0b"
      "5aDcFa0a.z0a5c0b.z.a0c.e" },
    { 32, 32, 8, 0,
      ".i0f.y0aFf0a.w0aFa2fFa0a.u0aFa2a8a2bEc2aFa0a.s0aFa2a8a2aEa8a2aEc2a0a.s0aFa2a8a2aEe0a8a0a.s0aFa2a8a2a8a2bEa0a7a0a.t0aFa2aEa8a2bEa7aFa1aFa0a.s0aFa2aEb0a"
      "Eb7aFb0a.u0aFa2aEd7aFb0a.u0h7b0k.j0a3bBqFb0a.i0a3aBk3fFb0a.i0a3bBb8aBa3h0g.j0a3bBb3a8b0g.p0a3h0a.v0a3f8a0a.w0a3d8b0b.w0a3cBd3a0a.w0a3dBd0a.w0b3cBd0a.x"
      "0a3cBc0a.y0a3cBb0a.x0a3e0a.w0b3e0a.w0a5b3d0a.x0a5aDa7b3a0a.y0a5bDa5a8a3aDa.y0a5bDa8a5aDa0a.y0b5aDcFa0a.z0a5c0b.z.a0c.t" },
    { 24, 32, 0, 0,
      ".h0f.m0b.b0aFf0a.k0aFb0b2fFb0a.j0aFb0a2b8bEb2bFa2a0a.i0a3aBa0a2a8aEa8a2aEb2aFa2a0a.b0a.f0a3aBa0a8a2aEa8aEc2aFa2a0a.a0aFa0a.e0a3aBb0a2dEa0a7b0a.b0aFa0a"
      ".e0a3aBb0a8b2aEa7aFa1a8a.c0aFa0a.e0a3bBb0aEb6aFd0a.c0a.g0a3aBb0aEa6a7aFc0a.l0a3bBb0c7c0a.m0a3aBc3b0d.n0a3aBd3bBb.o0a3aBh.o0a3aBg.o0a3bBf.p0a3cBc3aBa0a"
      ".o0a8a3dBb0a.p0a3cBd0a.o0a3dBd0a.o0b3cBc0a.q0a8a3bBc0a.q0a3dBa0a.q0a3d0a.p0b3d0a.p0a5b3d0a.p0a5aDa7b3a0a.q0a5bDa5a8a3aDa.q0a5bDa8a5aDa0a.q0b5aDcFa0a.r"
      "0a5c0b.s0c.e" },
    { 24, 29, 0, 3,
      ".g0f.q0aAbFd0a.e0a.i0a2fFb0a.c0aFa0a.g0a2b8bEb2bFa2a0a.b0aFa0a.f0a2b8aEa8a2aEb2aFa2a0a.b0aFa0a.f0a2a8a2aEa8aEc2aFa2a0a.c0a.g0a2a8a2dEa0a7b0a.l0a2aEa8b"
      "2aEa7aFa1a8a.m0a2aEa0aEb6aFd0a.m0a2aEb6a7aFc0b.n0e7c0bBa.n0a3c0dBb.m0a3aBi.m0aBb3bBe3aBa0a.k0aBb3a0a3aBd3aBa0a.k0aBb3a0b3aBc3aBb0a.j0aBb3a0b3dBd0a.i0a"
      "Bb3a0c3dBc0a.j0aBa3a0a.a0b3dBc0a.i0aBb0a.c0a3eBa0a.i0aBb0a.d0a3d0a.j0aBb3a0a.a0b3d0a.l0aBaFa0b5b3d0a.l0aFb0b5aDa7b3a0a.m0aFa0a.a0a5bDa5a8a3aDa.m0a.c0a"
      "5bDa8a5aDa0a.q0b5aDcFa0a.r0a5c0b.s0c.e" },
    { 24, 32, 8, 0,
      ".j0f.q0aAaFdAa0a.b0b.k0a2fFaAa0bFb0a.i0a2aAaEb2a8b2aFaAa0aFb0a.f0a.b0a2aEb2a8a2aEb2aFa2a0a3a0a.e0aFa0a.a0a2aEb2a8aEb8bFa2a0a3a0a.e0aFb0a.a0a7a0aEa2a8a"
      "2b8aFa2a0a3a0a.e0aFaBb0a.a1aFaEb2a8bEaFa2a0a3a0a.f0a3aBb0aFcEc0aEaFa2a0a3a0a.g0a3aBb0aFa7bEc2aFa0a3a0a.h0a3aBc7c0e3b0a.i0a3aBd0a3f0a.k0a3aBe3d0a.l0a3a"
      "Be3c0a.n0a3aBc3c0a.n0aBa0a3aBa3d0a.m0aBa3aBa3e0a.n0aBb3d8a0a.n0aBd3c0a.n0aBd3d0a.n0aBc3c0b.n0aBc3b8a0a.p0aBa3d0a.r0a3d0a.s0a3d0b.q0a3d5b0a.q0a3a7bDa5a"
      "0a.pDa3a8a5aDa5b0a.o0aDa5a8aDa5b0a.o0aFaDc5a0b.p0b5c0a.t0c.p" },
    { 24, 29, 8, 3,
      ".k0f.k0a.e0aAaFdAa0a.i0aFa0a.c0a2fFaAa0a.h0aFaBa.b0a2aAaEb2a8b2aFaAa0a.g0aFaBa.b0a2aEb2a8a2aEb2aFa2a0a.g0aBa.b0a2aEb2a8aEb8bFa2a0a.g0a3aBa.b0a7a0aEa2a"
      "8a2b8aFa2a0a.g0a3aBb0a.a1aFaEb2a8bEaFa2a0a.g0a3aBc0aFcEc0aEaFa2a0a.h0a3aBc0aFa7bEc2aFa0a.i0a3aBe3a7a0e.k0a3aBf3c0a.l0a3aBi3a0a.l0a3aBc3dBb0a.l0a3aBa3d"
      "8a3aBb0a.k0aBa3e8b3aBb0a.j0aBc3b8c0a3bBa0a.i0aBd3d0b3bBa0a.h0aBc3d8a0a.a0a3b0a.i0aBa3c8b0b.b0a3b0a.j0a3c0c.c0a3b0a.k0a3d0b.a0a3c0a.k0a3d5b0b7a3a0a.m0a"
      "3a7bDa5a0b7aFa0a.lDa3a8a5aDa5b0a.a0aFa0a.k0aDa5a8aDa5b0a.c0a.k0aFaDc5a0b.p0b5c0a.t0c.p" },
    // ---- skin 8: McMire (black and white) (Paso K4-75d: from the Vorticons levels of NetKeen) ----
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l7aFa0j.l0bFa0a8b0b8b0a7a.l0dFa0aFb0aFa0b.l0bFa0aFb7bFb0a7a.l8a7a0a7aFf7a0a.m0a8a7bFa0bFa7a0a.o0b7d0b.p0a8b7b8a0a.p0d"
      "8c7a0a.o0a7b0b7aFa8a0a.n0a7aFc0bFa8a0a.n0a7aFb0a7a0aFa8a0a.n0b8b0a7a0aFa8a0a.n0a7aFb0a7a0aFa8a0a.n0a7bFa0a7a0aFa0b.o0a7aFb0b7a8aFa0a.n0bFc8c0aFa0a.n0a"
      "7aFb8a0a8a0a7a0a.n0c8b0a8a0b.o0c8b0a8a0a.p0c8b0a8a0a.p0c8b0a8a0a.p0c8b0a8a0b.o0c8b0b7a8a0a.n0c8a7a0a7a8c0a.l0a7a0b7b8b0a8a0a.m0a7d8c0b.n0a8g0a.h" },
    { 24, 30, 0, 1,
      ".m0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0b7aFa0g.k0a8a0a7a0bFa0f.k0a8a0a8a0f8a0a.l0a8a0a8a0bFa0a7aFa0aFa0a.k0a8a0b8a7a0b7aFb0a.m0a8a0d8a7aFb0a.n0f8a"
      "7b0a.n0a7a0b8a7a0c.n0a7aFa7a0b8b0a.o0a7aFb7a0aFa8a0a.n0a7aFb0a7a0aFa8a0a.n0b8b0a7a0aFa8a0a.n0a7aFb0c7a0aFa0a.m0a7bFb0d7a0a.n0a7aFe0b.o0b7bFc0a.o0e7c0b"
      ".n0b8a0e8b0a.l0a8a7a0f8b0a.l0a8a7b0d8b0a.m0a8a7b8a0a8a0c.l0c8b7a0d.m0a8b0a8d0a.o0a8b7a0a8c0a.o0a8c7a0d.p0a8f0a.j" },
    { 24, 30, 0, 2,
      ".l0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0a7aFa0h.k0a8a7a0bFa0g.k0a8b0e8b0b.l0a8b0bFa0a7aFa0aFa7a0a.k0a8a0a8a7a0b7aFc0a.m0a8a0d7aFc0a.m0g8a7b0a.l0d8a"
      "7a8a0d.k0b8a7aFa0b7aFa7a0d.i0a7aFb8aFb0a7aFb0a7aFb0a.h0a7aFa7a8a0a7a0a7aFb0a7aFb0a.h0a7aFa0a8b7a0a7aFa0b7bFa0a.h0a8aFb0a8a0bFb0b8a0b.j0a7aFb0b7aFa0d.l"
      "0a7aFb7a8a0a8a0b.o0c7a8a7a0b.l0h7aFb0b.j0a8c0eFa8a0a8b0a.i0a8b7a0d8a0d8b0a.h0a8b7a0b8b0e8b0a.h0a8d0a8a0a.a0d8b0a.i0a8c0b.b0d8a0a.k0a8b0a.c0c8b0b.k0b.c"
      "0a7b0b7a8b0a.o0a8a7c8d0a.n0a8h0a.d" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0b7aFa0g.k0a8a0a7a0bFa0f.k0a8a0a8a0e8b0a.l0a8a0a8a0bFa0a7aFa0a7a0a.k0a8a0b8a7a0b7aFb0a.m0a8a0d8a7aFb0a.n0f8a"
      "7b0a.n0d7a8a0c.n0a8a7b0b7b0a.o0a7aFb7a0aFb0a.n0a7aFb0a7a0aFb0a.n0b8b0a7a0aFa0a.o0a7bFa0a7a0aFa0a.o0a7aFb0a8a0a7a0a.o0a7aFb0e.p0a8a7aFd0a.p0b7bFc0a.o0e"
      "7c0a.o0c7aFa0c8a0a.l0e8a0a8a0a8b0a.k0a8b0d8b0c.l0a8b0d8b0b.n0a8a0c8b0a.o0a8a7a0c8a0a.p0a8a7a0b8a0b.p0a8b7a0b7a0a.q0a8f0a.q0a8e0a.m" },
    { 24, 29, 0, 2,
      ".l0f.q0b8e0a.o0b8a0e8a0a.m0b8a0g8a0a.k0b8a0b7aFa0f.k0b8a0a7a0bFa0a8b0b.k0b8a0a8a0d8a0b.l0b8a0a8a0bFa0a7aFa0a.l0e8a7a0b7aFa0a.m0h7b0a.k0l.a0b.g0b8a0b8b"
      "0b7b0a.b0aFb0a.e0a7a0a8a0a8a7a0b7aFb7a0bFc0a.e0a7b0b7b0a7cFa8a0aFb7b0a.f0a7b0a7b0a7c0aFb7b0b.h0c7a0b7a0aFa0a7c0b.k0a7a0a7bFa0e.m0c7aFa0b.p0aFa7a0a7b0b"
      ".o0aFa8aFa0a8c0a.o0b8a0a8e0a.m0e8b0b8b0a.k0a8a0d8b0c8b0a.i0a8a7a0b8c0d8b0a.i0a8a7a0a8c0f8a0a.i0a8b7b0b.a0e8a0b.h0a8d0a.b0a7a0c7a8b0a.h0a8c0a.b0a8b7b8d"
      "0a.h0c.c0a8h0a.c" },
    { 24, 31, 0, 0,
      ".f0g.p0b8f0a.n0b8a0f8a0a.l0b8a0j.k0a8b0a7aFa0g.k0a8a0a7a0bFa0b8a0b.l0a8a0a8a0dFa0aFa7a0a.k0a8a0a8a0bFa0aFc0g.g8a0b8a7a0bFc0aFf0a.e0b8a0d8a7c0a7cFa7aFb"
      "0a.d0a7a0e7aFa8a0hFa0a.c0a7bFa8a0b8aFa7a0a7a0a.f0a.c0a8a7aFc7a0aFc0a7a0a.j0b8b0a7b0aFc0aFa0a.i0a7aFb0b8a7a0aFc0a7a0a.i0a7aFb0e8aFa7a0a8a0a.i0a7aFb0b.a"
      "7b0a7b8b0b.i0a7aFcEa7b0a8e0b.h0a7aFa7bEa7a0a8g0a.h0aFb0bFa7a0a8c0a8c0b.h0d4aFa0a8b0c8c0a.j0d8c0e8a0a.i0e8b0a.a0d8a0a.h0a8a0c8b0a.a0a8a0d.h0a8a7a0c8a0a"
      ".a0a8a7a0d.h0a8a7a0e.a0a8a7c0a.i0a8b7b8a0a.b0a8e0a.h0a8e0a.c0a8d0a.i0a8d0a.d0a8c0a.i0a8d0a.e0c.k0d.q" },
    { 24, 31, 0, 0,
      ".f0g.p0a8g0a.n0a8a0g8a0a.l0a8a0k.k0b7aFa0b8b0b8a0b.k0a7a0bFa0aFa0aFb0b.l0a8a0dFb7bFa0a.l0a8a0bFa0aFe0a.m0a8a7a0a8a7aFc7a0a.m0e8a7c8a0c.i0b7aFb0b7a8c0a"
      "7c0b.f0b8aFd0b7c0b7a8aFb0a.d0b7b8aFa7bFa0bFb0a7a0a8aFc0a.c0aFd0a8a7bFa0a7aFa0a7a0dFb0a.b0aFa7b0c8a7aFa0a7aFa0aFa0a.c0aFa0a.b0aFa0b.c0bFa0a7aFa0aFa0a.d"
      "0a.c0b.d0a7b0b7b0c.n0aEa7a0a8e0a.m0aFa7a0a8g0a.l0a4aFa0a8c0a8c0a.i0f8c0c8c0a.g0a7b0d8b0a.a0c8b0a.f0a8a7a0d8b0a.b0c8b0a.f0a8a7a0f.c0c8b0a.f0a8a7a0d.d0a"
      "7a0b8a0a.g0a8b7c0a.c0a7b0d.h0a8d0a.c0a8a7c0a.i0a8d0a.c0a8a7c0a.j0d.d0a8d0a.s0a8c0a.t0c.i" },
    { 24, 32, 0, 0,
      ".j0f.q0a8f0a.o0h8a0a.m0b7aFa0f8a0a.l0a7a0bFa0e8a0a.l0a8a0b7a0e8a0a.l0a8a0e8a0c.m0b8a7a0bFa0a8a7a.k0c.a0d7aFd0a.h0b8aFb0eFc7a0a.h0aFc8aFc7a0a8b7b8a0b.f"
      "0a7aFb8b7bFb0bFa0c8aFa7a0a.d0a7a0e7a8aFb0aFb0bFb8b0a.d0a.e0a7aFb0aFb0aFa7a8a7aFa0b.i0e7aFa0a7a0a8a7c0a.h0a7c0b7aFa0b.a0a8a7aFb0a.f0aFb7a0a8b7b0b.b0aFa"
      "7aFa7a0a.f0a8a0b8e0b.b0c7a0a.e0d8g0b.d0a.e0d8d0b8c0b.h0a7a0c8c0d8c0a.g0a8a7a0f.a0d8b0a.g0a8a7a0e.d0c8b0a.f0a8a7c0a.f0c8b0a.f0a8d0a.g0c8a0a.f0a8d0a.f0a"
      "8a7a0c.g0d.g0a8a7c0a.r0a8a7c0a.r0a8d0a.s0a8c0a.t0c.z.c" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0j7aFa.l0b8b0b8b0a7a0b.l0bFa0aFb0aFa0d.l0bFb7bFb0a7a0b.l0a7aFf7a0a7aFa.m0a7aFd7b8a0a.o0b7d0b.q0a8a7b8b0a.p0a8c0a7b8a"
      "0a.o0a8a7a0a8a7c0a.o0a8a7a0a8b7c0a.n0a8a7a0b8d0a.n0a8a7a0a8a0a7aFb0a.n0a8a7a0a8a0a7aFb0a.n0a8a7a0a8a0a7aFa7a0a.m0aFa0a8a0a8a7aFb0b.l0aFa0dFc7a0a.m0a7a"
      "0dFb7a8a0a.n0e8a0b8a0a.o0b8a0c8a0a.p0b8a0c8a0a.p0b8a0c8a0a.p0b8a0c8a0a.n0d8a0c8a0a.m0a8b7b8a0c8a0a.m0a8b0a8a7f0a.n0a8c7e0a.n0a8h0a.g" },
    { 24, 30, 0, 1,
      ".e0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0e7aFa0b8a0a.k0a8b0c8a0bFa0a8a0a.l0a7a0fFa0a8a0a.k0aFa0aFa7a0a8a0b7a0a8a0a.l0aFb7a0b8a7a0b8a0a.l0aFb7a0e8a0a"
      ".m0a7b0g.o0c8a7a0aFb7a0a.o0a8a7a0aFd0a.o0a8a7a0a7bFc0a.n0a8a7a0b7bFb0a.n0a8a7a0a8a0a8a7b0a.m0aFa0a7a0a7a0a7aFb0a.m0a7a0a8a0c7aFb0a.n0d7bFb7a0a.o0aFb7a"
      "Fb7a0a.o0bFc7b0a8a0a.m0c7c0e.m0f8c7a0a.n0d8c7b8a0a.n0e7a8a7a8a0a.p0d7b8a0b.q0a8d0a8a0a.p0a8c0a7b8a0a.p0a8a0a7b8a0a.p0a8e0a.g" },
    { 24, 30, 0, 2,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0e7aFa0b8a0a.k0a8b0c8a0bFa0a8a0a.l0b7a0eFa0a8a0a.k0aFa7a0aFa0a8a0b7a0a8a0a.l0aFc7a0a8a7a0b8a0a.l0aFc7a0d8a0a"
      ".m0a7c0g.n0c7a8a0a7bFb0b.k0d8a7a0a7aFd7a0b.h0aFb7a0a8a7a0a7a0a7aFa8aFb7a0a.g0aFb7a8a0a7a0b7a8a0a8bFb0a.g0aFa7b0a8b7a0b7a0a8a7aFb0a.h0b8a0a8a0a8a7a0b7a"
      "0a7aFa7a0a.j0c8c7a0bFc7a0a.l0c8c0aFb7a0a.n0d8b0c.n0e8b0a8a0a.m0d8d0a8b0c.i0d8d0c8a0a7a8a0a.h0d8a0g7b8a0a.h0d8b0d8a7b8b0a.i0d8a0a.b0a8d0a.i0e8b0a.b0a8b"
      "0a.i0a8c7d8a0a.b0b.i0a8i0a.m0a8i0a.i" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0e7aFa0b8a0a.k0a8b0c8a0bFa0a8a0a.l0a7a0fFa0a8a0a.k0aFa0aFa7a0a8a0b7a0a8a0a.l0aFb7a0b8a7a0b8a0a.l0aFb7a0e8a0a"
      ".m0a7b0g.o0c8a7a0b8b0a.o0a8a7a0b7aFb7a0a.n0a8a7a0a7bFc0a.n0a8a7a0c7aFc0a.n0a7a0b8a0a8b7a0a.n0a8a7a0a7a0a7bFa0a.n0a8a7a0c7aFb0a.n0d7aFc7a0a.n0aFb7aFb7b"
      "0a.n0bFc7b0b.o0b7c0b8b0a.n0g8a0b.n0b8a0c8b0d.m0e8b0b7a8a0a.m0e8b0a8b0a.o0d8b0b.q0f.r0e7a0a.p0a8b0b7b8a0a.n0a8b7d8a0a.o0a8f0a.d" },
    { 24, 29, 0, 2,
      ".f0f.q0a8f0a.o0h8a0a.m0j8a0a.l0e7aFa0c8a0a.l0a8a0b8a0bFa0b8a0a.m0fFa0b8a0a.m0aFa7a8a0b7a0b8a0a.m0aFa7a0a8a7a0c8a0a.m0a7b0e8a0a.l0b.a0l.h0aFb0a.b0a7b0c"
      "8a7a0aFa0b.f0aFc0b7bFb7a0bFa0a7a8aFa0a.e0a7cFa0a8aFd7a0aFa0b7aFa0a.f0a8a7aFb7bFa7aFb0aFa0a7b0a.h0b7bFa8a7a0a7aFa0aFa0c.k0a7b0b7bFa0a7a0a.n0d7c0c.q0h.p"
      "0e8b0a.o0e8c0b.m0c8a0b8b0d.l0c8a0b8e7a0a.k0c8a0c8d7a8a0a.j0c8b0e7b8a0a.i0e8a0a.a0b7b8b0a.h0a8b7d0a.a0a8e0a.g0a8g0a.a0a8d0a.h0a8g0a.b0d.e" },
    { 24, 31, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.l0g7aFa0b8a0a.k0a8a0d8a0bFa0a8a0a.l0c8b0cFa0a8a0a.l8aFa8a0a7a8a0b7a0a8a0a.f0g8aFc0a8a7a0b8a0a.e0aFf0aFc7a0f.e0aFb7aFa7c0a7c0e"
      "8a0b.d0aFa0g8b7b0e7a0a.e0a.f0a8a0a8a7bFa0a7aFc0a.k0a7a0a7aFc0a8a7aFc0a.j0a8a0a7aFb0a8b0a8b7a0a.j0a7a0a7aFb0a8a7a0b7aFa7a0a.i0a8a0a7aFa0a8a7a0b7bFa7a0a"
      ".h0d8b0a8a0a.a0a7aFb7a0a.g0kFc7a0a.h0d8a0c8b0a7bFb0a.g0d8b0d8b0bFb0a.g0c8c0d8b0d.h0c8b0f8b0a.j0c8b0a.a0d8b0b.j0c8a7a0a.a0d8b7a0a.i0d7a8a0a.a0c8b7a8a0a"
      ".i0a8a7b8a0a.a0d8a7a8a0a.i0a8d0a.b0d7a8a0a.i0a8c0a.c0a8b7b8a0a.j0c.d0a8e0a.q0a8d0a.s0d.c" },
    { 24, 30, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.l0i7aFa0b.k0a8b0b8a0b8a0bFa0a.l0bFb0a7a0dFa0a.l0aFa7bFb0a8a0b7a0a.l0aFe0b8a7a0b.l0a7aFc7a8a0b8a0a.k0c8a7c8a0f.h0b8a7b0a8c7aFa"
      "0a7aFb0b.f0bFa7a8b0a7a8a7aFa0a7aFb7aFa7a0a.d0aFc0a7a0b7aFc0a7b8a7bFa7a0a.b0aFb7aFa0d7aFb7a0a7a8a0a8aFc0a.b0aFa0c.b0bFc0a7a8a0c7bFa0a.c0a.d0a8a0a7aFb0a"
      "8a0a.c0bFa0a.h0a8a0a7c0a8a0a.e0b.h0j.m0h8b0b.l0c8b0c8c0a.k0c8c0c8c0d.h0c8b0a.a0c8d0a8a0a.g0c8b0a.b0d8c7a0a.g0c8b0a.c0f7a0a.h0c8a7a0a.d0d8a0a.h0d7a0a.d"
      "0a8d0a.h0a8a7b8a0a.d0a8c0a.i0a8d0a.e0c.j0a8c0a.t0c.m" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0e7aFa0a8a0a.l0f7a0bFa0b.l0f8a0bFa0b.m0c8a0dFa0b.n7a8a0aFa0a8a7a0a8a0a.m0aFd7a0g.l0a7aFc0dFa8a7a0a.j0b8a7b8b7a0aFa8aFc0a"
      ".g0b7a0d7aFa0b7a8a7aFc0a.e0b8a7b0a8a7aFb0a7a8a0b8aFb0a.e0a8a7a8b0a7aFc0a7a8a0a.a0c.e0a8b7a0a8a0a7aFc0a7a0a.i0a7aFa7a0a.a0b7aFa7b0a7a0a.h0a7aFa7aFa0a.a"
      "0b8b0e.h0a7a0c.a0f8b0b.i0a.c0g8c0b.k0c8b0d8b0c.i0c8c0d8d7a0a.h0c8a0c.a0c8c7a0a.g0c8a0b.d0e7a0a.g0c8a0b.e0a8a7b8a0a.g0e.f0a8d0a.g0c7a8a0a.e0a8c0a.g0a8a"
      "7c8a0a.f0c.h0a8e0a.p0a8e0a.r0a8c0a.t0c.z.p" },
    { 24, 30, 0, 2,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a7a0a8a0aFb0a8a0aFa0a.l0cFb7bFb0c.l0a8a0aFf0aFa0a.l0c7aFd7a0c.l0b8a7f8a0b.m0b8a7bFa7a8a0b.o0a8b7b8b0a.o0a7a0b8b0b7a0a.m0a7a"
      "Fb0a7b0aFc0a.l0aFa7aFa0aFb0aFa7aFa0a.k0a8a7a8a7a0aFb0aFa8b7a0a.j0a7aFa8a7a0aFb0aFa8a7aFa0a.j0a7aFa0a7a0aFb0aFa0a7aFa0a.j0a7aFa0a7a0aFb0aFa0a7aFa0a.j0a"
      "7b8a0b7b0a7a0a7aFa0a.j0a7aFa0b8e0aFb0a.j0aFc0a8b0a8b0aFb0a.k0aFb0a8a0c8b0b.m0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a7a0e8b0a.m0a"
      "8a7c8b7c8a0a.k0a8f0a8e0a.j0a8f0a8e0a.e" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0aFa0hFa0a.l0c8b0b8b0c.l0cFa0aFb0aFa0c.l0a8a0aFb7bFb0aFa0a.l0cFf0a8a0a.l0b8a7aFd7a8a0b.m0b8a7d8a0b.o0a8b7b8b0a.n0b7a"
      "0b8b0b7a0b.k0a7aFc0a7b0aFd0a.i0a8aFb7aFa0aFb0aFa7aFa7aFa0a.g0a7aFa8a7a8a7a0aFb0aFa8bFc0a.f0a7aFa0b8a7a0aFb0aFa8a0b7aFa0a.f0a7bFb0a7a0aFb0aFa0a7aFb7a0a"
      ".g0a7bFa7a0bFb0aFa7aFa7b0a.j0aFb0b7b0a7aFb0b.l0c8e0b.n0b8c0a8c0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a7a0e8b0a.m"
      "0a8a7c8b7c8a0a.k0a8f0a8e0a.j0a8f0a8e0a.e" },
    { 24, 32, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0a7a0hFa0a.l0c8b0b8b0c.l0cFa0aFb0aFa0c.l0a8a0aFb7bFb0aFa0a.l0cFf0a8a0a.l0b8a7aFd7a8a0b.m0b8a7d8a0b.o0a8b7b8b0a.n0b7a"
      "0b8b0b7a0a.l0a7aFc0a7aFa8aFc0a.j0a8aFb7aFa0aFa8aFa8a7aFb0a.h0a7aFa8a7a8a7a0aFa8aFa7aFa8aFa0a.h0a7aFa0b8a7a0aFa0a7aFb8aFa0a.h0a7bFb0a7a0aFb0a7aFc0a.i0a"
      "7bFa7a0bFb0b7b0a.l0aFb0b7b0a7a0b.n0c8e0b.n0b8c0a8c0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0b8b0c8b0a.n0a7a0e8b0a.m0a8a7c8b7c8a"
      "0a.k0a8f0a8e0a.j0a8f0a8e0a.e" },
    { 24, 20, 0, 12,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0a8a0hFa0a.k0aFb0j.h0b7aFc0a8b0b8b0c.g0a7aFb7c0a7a0aFb0aFa0aFa0b.f0a7c0c8a7aFa7bFb8a0a7aFa0b.d0a8a7c0b8a7aFd7a8a0a7a"
      "0aFb0a.d0c8b7a0a8a7d8a7b0bFb0a.f0b8b0b8c0b8c0a7b0a.e0f8d0h.e0d8b0b8b0b8d0b.e0d8b0i8d0a.d0c8b0c.c0e8d0a.c0c8b0a8a0a.e0e7b0a.b0a8b7c8b0a.f0a8a7c8b0a.a0a"
      "8f0a.g0a8f0a.a0a8e0a.q" },
    { 24, 28, 0, 4,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.h0a.b0kFa0a.g0aFa0bFa0b8b0b8b0a7a0b.g0a7a0a8a7a0b7a0aFb0a7a0d.h0a8a7aFa0b7aFa7bFb0a8a0b.h0a7aFa0c7aFe0b7a0a.i0a7aFa0a"
      "8bFd7a0a8a0a.k0a7aFa0a8b7dFa0b.l0b8a7a0a8b7a8b0a7a0a.m0a8a0a7b0b7aFb7a0a.m0c7b0a8a7a8aFb0b.l0b8a7a0a8c7aFb7a0a.l0b7a0bFa0aFa0a7aFa7a0a.j0c8a7a0a7aFa0a"
      ".a0c.j0j.m0d8a0c8b0b.l0c8a0d8c0a.l0c8b0d8b0b.l0c8b0c8c0a.m0h8b0a.l0a8b7b0a.a0c8a0a.l0a8d0a.a0c8a7a0a.q0a8a7c8a0a.q0a8e0a.q0a8e0a.c" },
    { 32, 22, 0, 1,
      ".l0g.x0a8g0a.v0a8a0g8a0a.u0k.t0a7a0iFa0a.s0dFb0aFb0d.a0a.a0b.i0a.a0a.b0cFa0a8aFa0a8aFa0c.aFa0aFb0a.g0aFa0aFa0a.a0a8a0aFa0bFa0bFa0aFa0bFb7aFb0a.e0aFd0e"
      "7aFb7aFb7a0cFb7cFa0a.e0aFc7b8a0c7b0c7a0c7aFc7aFa0a.g0aFa7a8a7aFa7b0a8aFa8cFa0b7aFa7c0b.i0d7a8aFa7a8bFc0bFa7a0d.n0c8aFa0b7c0a7a0c.t0a8a0bFc0d.e0b.h0c.a"
      "0f8c0b8b0b.b0a8b0a.f0a8c0b8c0b8a0c8e0b8d0a.e0a8c7b8d0f8e7a8b0c.e0d8a7b8a0j8b7b8a0c.g0d8a7b0l7a8b0c.h0d8a0b.a0d.d0b7a8a0c.j0e.l0a8a0c.k0c.n0c.e" },
    { 24, 25, 0, 7,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0l.l0a7a0hFa0a.l0cFb0aFb0d.l0bFb0a8bFb0c.l0bFb0cFb0aFa0a.l0cFb0aFb0d.m0a8a0bFa0b8a0b.n0b7aFa0aFb8a0b.m0a8a7a8a0aFb0a7a0aFa0a"
      ".l0a7c8a0b7bFb0a.l0a7a8a0b8b0b8b0a.l0a8aFb8a7a8a7a8a7aFa0a.m0a7aFc7bFa7a0b.m0b8a7a8a7a8a7a0b.n0h8a0a.n0c8b0b8b0a.m0d8b0b8b0a.m0d8b0b8c0a.k0a7a0b8b0d8c"
      "0a.i0a8a7a0b8a0b.a0d8a7a0a.h0a8a7b0c.c0c7b8a.i0a8d0a.b0a8d0a8a.g" },
    { 32, 30, -8, 2,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.t0a8a0e7aFa0b8a0a.s0a8b0c8a0bFa0a8a0a.t0a7a8a0eFa0a8a0a.f0a.l0aFb0aFa7a8a0b7a0a8a0a.f0h.f0aFc7a0a8a7a0b8a0a.f0a7g"
      "0a.e0aFc7a0f.g0a8c0a8c7a0f7c0h.f0d8a0bFb7a8a0aFc0c7a8a7a0bFc0b.g8a0a.a0a8aFb7a0a7c8b0a8a7a0b7aFb7a8a7a0a.f0b.b0aFc0g8a7a0a7d8aFb7a0a.j0c.f0b8a0a7b8a0a"
      "7aFb7a0a.t0a7a0a7c8a0aFb0a.u0a8a0b7c0c.w0a7a0b7b0a.y0d7a8b0a.w0d8d0a.v0c8f0a.u0c8e0c.u0b8c0c8a0a8a0b.s0b8b0d8e0b.q0b8b0f8c7a8a0a.p0c8b0a.a0f7a8a0a.q0c"
      "8a0a.c0a7d8a0a.n0a8b7c0a8a0a.a0a8c7a8a0a.n0a8d7d0a.a0a8d0b.n0a8h0a.i" },
    { 32, 31, -8, 0,
      ".p0g.x0a8f0b.v0h8a0b.t0g7aFa0a8a0b.s0a8b0c8a0bFa0a8a0a.t0a7a8a0eFa0a8a0a.f0a.l0aFb0aFa7a8a0b7a0a8a0a.f0h.f0aFc7a0a8a7a0b8a0a.f0a7g0a.e0aFc7a0f.g0a8c0a"
      "8c7a0f7c0g.g0d8a0bFb7a8aFc7a0c8b0bFc0c.g8a0a.a0a8aFb7d8a7b0a8a7a0aFa7aFc7aFa0b.e0b.b0aFc0e8a0a7aFa0aFb7b8a7bFb0a.i0c.d0a8a0a7b0a7aFa7b0a7aFd0a.p0b8a7a"
      "0a7aFa7a0c7bFb0a.p0a8a0a7aFa0a7aFa0a.b0cFa0a.q0b7b0a7bFa0a.d0a.q0c8a7a0b8aFa0a.u0g8b0b.u0b8c0b8c0a.t0b8c0c8c0b.s0b8b0b.a0b8c0a.s0c8b0e8b0b.s0e7a0d8b0b"
      ".s0b8a7b0f8b0a.s0a7b8a0a.a0e7a0a.s0a8c0a.b0d7a0a.s0a8c0a.b0a8a7c0a.t0c.c0a8a7b8a0a.z0a8d0a.z.a0d.c" },
    { 32, 29, 0, 2,
      ".l0f.y0a8f0a.w0a8a0f8a0a.v0j.u0a7a0hFa0a.t0l.t0c8b0b8b0c.t0a8a0aFa0aFb0aFa0aFa0g.o0bFb7bFb0c7aFb7aFb0a.n0a7aFf0b7aFa7b0a7bFa0a.n0a7aFd7aFa0a7a8a7a0eFa"
      "0a.l0c8b7bFb0a7a0b.e0a.m0a7aFa0bFd0b.u0a7c0bFc0b.u0a8aFb7a0aFb7a0b.u0a7aFb7a0a7a8b0a8a0a.u0a7aFa0a8g0a.t0a7aFa0a8b0b8c0a.t0b7aFa0e8c0a.r0b8a0a8b0a.a0c"
      "8b0a.r0b8a0a8b0a.a0e8a0a.p0c8a0a8a7a0a.b0d8a0a.p0b8b0a8a7a0a.c0e.p0b8b0a8a7a0a.c0a8a7b0a.p0a7a8b0a8a7a0a.c0a8c0a.o0a8a7b0b8a0b.c0a8c0a.o0a8d0d.d0c.q0a"
      "8c.z.c0c.s" },
    { 24, 40, 0, -8,
      ".j0c.t0a7c0a.s0a8b7a0a.s0a8b7a0a.s0a8b7a0a.s0b8a7a0a.r0aFb8a7a0a.r0aFc7a0a.r0aFb8a0d.p0a7aFa0d8a0b.n0a7b0b8b0b8a0a.m0a7aFa0a8a0b8a7a0c.l0a7aFa0bFb0aFa"
      "0aFa0a.l0a7aFa0aFa7bFb0c.l0a7aFa0aFe0c.l0a7aFa0aFd7a0a7a0a.l0a7aFa0a7e8a0a.m0a7a8a0a7bFa7b0a.n0a8aFb0a8a7b8a0a.n0a7aFb0aFc0d.l0a7aFb0aFc0aFc0a.k0a7b0a"
      "7aFb0a7bFa8aFa0a.k0a7a0aFb7a0a7a0a8a7aFb0a.j0a7a0aFb0a7a0a.a0a8a7aFa0a.j0a7a0a7b0a7a0a.a0a7aFc0a.h0c8e0a.b0bFb0a.h0b8g0a.b0a7aFa0a.h0b8c0b8c0a.b0b.h0b"
      "8c0e8b0a.k0b8c0a.a0d8a0a.k0b8c0a.b0d8a0a.j0b8b0b.b0d8a0a.j0b8b0b.c0e.j0c8a0a.c0a8a7b8b0a.i0e.d0a8d0a.i0a8a7b8a.e0a8c0a.i0a8d.f0c.j0a8d.s0a8c0a.t0c.m" },
    { 24, 40, 0, -8,
      ".j0c.t0a7c0a.s0a8b7a0a.s0a8b7a0a.s0a8b7a0a.s0b8b0a.s0a7aFb7a0a.r0aFd0a.q0aFb8bFa7a0a.o0a7aFb0b7bFa0a.m0bFb0d7aFa0a.m0a7aFa0a8a0b8a0a7aFa0a.k0a7aFb0bFb"
      "0b7aFa0a.k0a7aFb0aFa7bFa0a7aFb0a.j0a7aFb0aFd0a7bFa0a.j0a7aFa7a0aFd0a7bFa0a.j0a7aFb0a7d0a7bFa0a.j0a7aFa7a0a7bFa7a8c7a0a.j0a8bFa7a0a8bFa0a7aFb0a.j0a8a7a"
      "Fb0a7c0a8a7a0a.l0a7aFb0aFb7a0a7aFa0a.l0a7bFa0aFa7b0a7aFa0a.l0a8a7b0a7c0a7a0a.n0a7aFa0aFa7aFa0aFa0a.n0a7b0a7aFb0aFa0a.n0a7a0a7aFc0aFa0a.n0a8a0a7cFa0a7a"
      "0a.n0c8e0b.n0c8f0a.m0c8c0a8c0b.l0c8c0a8c0b.l0c8b0a.a0a8c0b.k0b8c0a.a0b8b0b.j0c8b0b.a0b8b0b.j0c8b0b.a0b8c0a.j0c8b0b.b0b8b0b.i0f.c0f.h0a8a7c8a0a.b0a8a7c"
      "8a0a.h0a8e0a.b0a8f0a.g0a8e0a.b0a8f0a.c" },
    { 32, 30, 0, 2,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0bFa7a0g.s0a8a0aFa0b8a0f.s0a8a0aFa0f8a0a.t0a8a0a7a0b8a0a7aFa0aFa0a.l0a.f0a8a0b7a8a0b7aFb0a.f0h.g0a8a0d8a7aFb"
      "0a.e0a7g0a.g0p7a8c0a8c0a.e0c7b0aFd7aFd0a8a7aFb0b8a0d.d0a8a0a8a7a0aFc7b8a7d0a7aFb8a0a.a0a8a.f0a7a0b7a0aFa7d8a0f7aFb0a.b0b.f0a7b0a7a0a7c8aFa0a.f0c.l0c7a"
      "0a7bFb0a.x0a7a0a7cFa0a.x0a8a0a7aFb0a.y0d8c0a.w0e8d0a.v0f8c0a.v0h8b0a.s0d8a0e8b0a.q0f8b0e8a0a.p0a8b0c8c0e8a0a.p0a8b0b8b0b.a0d8a0a.p0a8c7b0a.c0c8a0b.q0a"
      "8e0a.a0a8a0a7c8b0a.o0b8d0a.a0a8h0a.v0a8h0a.m" },
    { 32, 31, 0, 0,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0bFa7a0g.s0a8a0aFa0b8a0f.s0a8a0aFa0f8a0a.m0a.f0a8a0a7a0b8a0a7aFa0aFa0a.e0h.f0a8a0b7a8a0b7aFb0a.e0a7g0a.g0a8a"
      "0n7a8c0a8c0a.g0e7aFb7aFe8a7aFb0b8a0d.e0b8a0a7a0a7aFb7a8a7d0a7aFb8a0a.a0a8a.g0a7a8c0a7aFa7c8a0e7aFb0a.b0b.g0a7b8a0b7aFa7aFa0b8a.d0c.m0d7cFa0a7a0a.w0b7b"
      "Fa7b8a0a.w0b7aFb0a8a0a.x0b7c0a8b0a.v0d8f0a.u0c8c0b8b0a.t0d8b0d8b0a.s0c8b0a.a0c8b0a.r0d8b0e8b0a.q0d8b0b8a0b8a0b.q0a8a0b8b0c8a7b0b.r0a8a0e.a0a8b7a0a.s0a"
      "8a7a0c.b0a8c0a.s0a8a7b8a0a.b0a8c0a.s0a8d0a.c0c.t0a8d0a.z.a0d.y" },
    { 24, 31, 0, 0,
      ".i0f.c0a.m0a8f0a.a0aFa0a.k0a8a0f8a0bFa0a.j0a8a0h8a0aFa0a.i0a8a0b7aFa0i.i0a8a0a7a0bFa0f.k0a8a0a8a0f8a0a.l0a8a0a8a0bFa0a7aFa0aFa0a.k0a8a0b8a7a0b7aFb0a.m"
      "0a8a0d8a7aFb0a.a0a.l0f7c0bFa0a.k0a7a0bFb0cFc0a.k0a7a0aFd0a7aFc0a.j0a7a0a7aFb7f8a0a.j0a7a0a7c8d0c.k0a7a0a7aFa8b0c.m0a7a0a7aFd0a.o0a8a0a7aFc0a.p0b7a0e.p"
      "0b8aFa8c0b.p0bFa0a8d0a.o0e8d0a.o0a8a0c8c0a.n0c8a0c8b0a.n0a8a0e8a0a.o0c8a0b8a0a.p0b8b7b0a.q0b8d7a0a.q0b8e0a.r0a8d0a.s0d.j" },
    { 24, 27, 0, 0,
      ".i0f.a0c.m0a8f0aFc0a.k0a8a0f8a0aFb0a.j0a8a0h8aFb0a.i0a8a0b7aFa0g7a0a.i0a8a0a7a0bFa0e7aFa.j0a8a0a8a0g7aFb0a.i0a8a0a8a0bFa0a7bFb7aFa0a.i0a8a0b8a7a0b8aFb"
      "7a0b.k0a8a0dFa7aFa7a0b.m0d7aFb8a7a0a.n0a8a0a7aFb7b0a.o0a7a0a7aFa7b0a.p0a7a0a7c0a.p0a7b0a7b8a0a.p0a8a7a0a8a7a0d.n0d7a0b8c0a.m0a7a8aFa8g0a.l0b7aFa0e8b0a"
      ".l0a8a0g8b0a.m0a8a0e8b0a.o0b8a0b8a0b.p0a8b7b0b.q0a8d7a8a0a.q0a8e0a.r0a8d0a.t0c.i" },
    { 24, 31, 0, 0,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0b7aFa0h.j0a8a0a7a0bFa0eFb0a.i0a8a0a8a0f8a0aFb0a.i0a8a0a8a0bFa0a7aFa0aFc0a.i0a8a0b8a7a0b7aFb7aFa7a0a.j0a8a0d"
      "8a7aFb7b0b.k0f7cFa0aFa0a.k0a8a0bFa7a0aFc7aFa0a.k0a7a0aFc8aFb7a0b.l0b8aFc8a7b0a.m0a8a0a7a8b0a8a7a0a.n0a7a0a7b8b0a.p0a7a0a7aFc0a.p0a8a0c7b0b.p0b7a8a0a8b"
      "0b.o0a8a0a8aFa0a8b0a.p0bFa8a0a8c0a.q0d8b0a.r0d8a0a.r0d8a0a.r0d8a0a.q0a8b0a8a0a.r0a8b7b0a.r0a8d7a0a.r0a8e0a.r0a8d0a.s0d.g" },
    { 24, 27, 0, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0b7aFa0g.k0a8a0a7a0bFa0f.k0a8a0a8a0f8a0a.l0a8a0a8a0bFa0a7aFa0aFa0a.k0a8a0b8a7a0b7aFb0a.a0a.k0a8a0d8a7aFb0bFa"
      "0a.k0f7c0bFa0a.k0a8a7bFc8aFc0a.l0a7aFf8aFc0a.k0a7bFd7a8a7c0a.k0a8a7a8e0d.m0a8a7c0a8b.p0b7a0a8b0b8b0a.m0b8aFa0c8d0b.l0b8b0c8c0a8a0a.l0j8a0a.n0g8b0a.m0a"
      "8c7a0b8b0a.n0a8d7b8a0a8a0a.m0a8f7a0a8a0a.n0a8e0a.a0a.p0b8c0a.t0c.e" },
    { 24, 26, 0, 0,
      ".h0e.r0a8e.q0a8a0e.p0a8a0f.p0e8a7a8a.p0c8b7aFa0a.p0cFa0aFb7a.q0aFa0aFa7bFa.q0dFc.r0a7aFa0d.d0b.k0a7aFe0dFa7a0a.j0a7aFa7aFg7a0b.k0d7bFd8aFa0a.j0a8b7b0b"
      "7c8a7aFa0a.k0a8b0f8a7b0a.l0a7a8b.d0c.l0b8b0b.c0c.l0b8d0c8c0a.k0c8b0c8e0a.k0c8a0b8e0b.k0a8a7b0b8b0d.l0a8b7b8a0c8b7a0a.k0a8e0b8d0a.l0a8d0b8d0a.m0a8c0a.a"
      "0a8b0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.t8d0a.s0d8a0a.r0e8a0a.q0a7aFa0c8a0a.p8a0bFa0b8a0a.p0cFa0b8a0a.p8a0b7a0b8a0a.j0a.e0a8a7a0c8a0a.i0aFa0a.g0b8a0a.j0aFa0k.l0a7aFd7aFa0b8a0a.k0a7bFc7a"
      "Fc0aFa0a.k0a8a7c8bFc0aFa0a.l0d8cFb0aFa0a.o8b7c0aFa0a.m0e8b0bFa0a.l0b8i0a.l0c8d0d.l0k.m0g.q0d8b7b8a0a.m0a8a0b8f0a.m0a8a0b8f0a.n0c8e0a.r0a8b0b.t0b.p" },
    { 24, 27, 0, 0,
      ".o0e.r0e8a0a.p0g8a0a.n0a7a0g8a0a.m0bFa0f8a0a.l0b7a0g8a0a.l0a8a0i.m0i7a0a.m0h8a0a.j0a7aFa0a7a8a0d8a0b.k0a7a8a7aFa7a0a7a0d7a0a.j0a7a8aFc0aFb7a0bFa0a.k0a"
      "8a7aFb0aFc0aFb0a.j0a7a8a7aFa0bFc0aFa7a0a.k0a7a8a7a0aFc0aFa7a8a0a.l0a7a0b7aFb0a7b0a.l0d8a7b0b8a0c.k0c8g0a7a8a0a.j0i8b0c.k0d.d0b8b0a.l0c.e0a8a0a.l0c8a.e"
      "8a0a8a0a.j0a8a7a8b.e8a7a8a0a.i0a8c7a0a.f8b0a.j0a8c0a.f8a0a.l0a8a0a.g0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.c0f.m0aFa0a.a0a8f0a.l0aFa0b8a0f8a0a.k0aFa0a8a0h8a0a.j0c8a0e7aFa0b8a0a.k0a8a0d8a0bFa0a8a0a.l0a7a8a0eFa0a8a0a.k0aFb0aFa7a8a0b7a0a8a0a.l0aFc7a0a8a7a"
      "0b8a0a.j0a.a0aFc7a0d8a0a.j0aFa0b7c0g.j0aFb7a0c7a0b7aFa0a.k0aFe7aFb0bFb0a.j0a7cFc8aFb0bFa0a.k0c7c8a7bFa0aFa0a.n0c8b7b0aFb0a.o0a7cFa0aFb0a.p0a7bFa0a7aFa"
      "0a.o0b8a7b0a8b0a.o0c8c0a8a0a.n0b8e0b.n0b8d0b8a0a.n0b8b0c8a0a.o0c8b0c8a0a.o0d8a0b7a0a.p0d7a0a8a0a.p0b7b8b0a.p0a8a7b8c0a.p0a8e0a.q0a8c0b.s0c.l" },
    { 24, 28, 8, 0,
      ".d0c.a0f.m0aFc0a8f0a.l0aFb0a8a0f8a0a.k0aFa7a8a0h8a0a.j0a7aFa7a0e7aFa0b8a0a.j7bFa8a0c8a0bFa0a8a0a.i0aFa7aFa7a8a0eFa0a8a0a.i0aFa7bFa0aFa7a8a0b7a0a8a0a.j"
      "0b7aFc7a0a8a7a0b8a0a.l0a7aFb7a0d8a0a.m0a7bFa8aFa7a0c.o0a7a8a7aFb0aFa0a.p0a8a7aFc0aFa0a.p0a7bFb0aFa0a.p0a8a7bFa0aFa0a.q0a8a7b0aFb0a.m0d7c0a7aFa0a.l0c8d"
      "0b8b0a.l0e8f0a.l0g8c0b.l0d8b0f.m0d8b0d.o0d8a7a8a0a.q0b7b8b0a.p0a8f0a.p0a8e0a.q0a8c0b.s0c.l" },
    { 24, 31, 8, 0,
      ".h0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0b8a0e7aFa0b8a0a.i0aFb8a0d8a0bFa0a8a0a.i0aFb0b8a0eFa0a8a0a.i0aFb7aFa0aFa7a8a0b7a0a8a0a.i0a7aFa0aFc7a0a8a7a0b8a0a"
      ".i0a7aFe7a0d8a0a.j0aFc7c0f.k0aFa7aFb0b7aFa0a7b0a.l0a7aFc7aFc0aFa0a.m0a7aFb8a7aFb0aFa0a.n0a7b8a7c0aFb0a.p0a8c0aFb0a.o0a8a7c0aFb0a.o0b8b7a0a7aFa0a.n0e8c"
      "0a.n0d8d0b.n0c8c0c.n0e8a0b.p0d8a0b.q0d8b0a.r0d8a0a.r0d7a0a.r0a8a7b8b0a.p0a8f0a.p0a8e0a.q0a8c0b.s0c.o" },
    { 24, 37, 8, -7,
      ".h0c.t0a7c0a.s0a8b7a0a.s0a8b7a0a.s0a8b7a0a.s0a8b7a0a.s0b8a7a0a.s0aFa0g.n0aFa0b8f0b.l0aFa0a8a0f8a0a.m0j8a0a.l0b8a0c7aFa0b8a0a.k0a7aFa0a8a0dFa0b8a0a.k0a"
      "Fc0dFa0b8a0a.j0aFc7a0a8a0b7a0b8a0a.j0a7aFa7a0c8a7a0b8a0a.h0b.b0a7b8a0e8a0a.h0aFb0b.a0g8a0a.i0aFc7a0b7a0f.k0a7aFb8aFc0a7aFb0a.k0a8a7b8a7aFb0aFc0a.l0a8b"
      "7bFb0aFb0a.n0c7c0aFa7a0a.o0b7b0a7b0a.o0e7b0a.o0c8d0a.p0b8d0b.o0b8d0b.p0b8b0c.q0c8a0c.r0c8b0b.r0d8b0a.r0b7b8b0a.p0a8a7b8c0a.p0a8e0a.q0a8c0b.s0c.o" },
    { 24, 37, 0, -7,
      ".k0c.t0a7c0a.s0a8b7a0a.s0a8b7a0a.r0b8b7a0a.r0c8a7a0a.q0c8a7a0b.p0a8b0a8a7aFb0b.m0a8a0c8aFd0a.l0a8a0e8aFc0a.l0a8a0bFb0a7aFb0b.k0a8a0bFa0cFb0aFa7a0a.j0a"
      "8a0bFa0b7aFb0aFa0a.k0a8a0cFa0a7aFa7aFc0a.k0a8a0c8a7b0a7aFa7a0a.l0a8a0b8b7a0a7b0a.b0a.k0b8a7a8a0a8a0b.a0bFa0a.k0a7aFa7a0a7aFa0b7a0aFa0a.k0a7aFb7a0b.c0a"
      "Fa0a.k0a7bFa7a0aFa.d0a.l0a8a7aFb0a7a.q0b7aFc0a.q0a7a0a7aFb0a.r0b7bFa0b.q0a8a0b8c0a.p0e8c0a.p0e8b0a.q0e8b0a.r0c8b0a.r0c8b0a.r0c8a0b.q0c8a0b.q0a8b7b0b.q"
      "0a8d7a0a.r0a8e0a.r0a8d0a.s0d.f" },
    { 24, 32, 0, 3,
      ".g0f.q0a8f0a.e0a.i0a8a0f8a0a.c0aFa0a.h0bFa0f8a0a.b0aFa0a.g0b7a0aFa0e8a0a.b0aFa0a.g0a8a0bFa0e8a0a.c0a.h0a8a0d8a0b8a0a.m0b7a0bFa0aFb0a.n0eFb7bFa0a.n0c7a"
      "Fd0b.o0c7d0bFa.n0a7b0a8c7a0aFa.m0a7aFc0a7aFb0a7a.m0aFb7bFa0aFc0a.m0aFb7a0a7a0a7aFb0b.l0a8a7a8a0a7b0aFb0c.k0a7aFa7a0b7a0a7b8b0b.j0a7aFa7a0c7a0a8d0a.k0a"
      "Fa7a0a.a0e8c0a.j0a7aFa0a.c0d8b0a.j0a7aFa0a.d0c8a0b.j0a8aFa7a0a.b0f.l0aFb0a.a0a8a0b8a0b.k0a7a8bFa0a8b7a0c.l0a7a8b0b8c7b8a0a.l0a8a7a0c8f0a.k0a8a7a0a.a0c"
      "8d0a.k0a8a7a0a.d0a8b0a.l0a8a7a0a.e0b.m0a8a0b.t0d.z.k" },
    { 24, 30, 8, 4,
      ".d0a.h0d.j0aFa0a.e0b8d0a.i0aFb0a.c0a8a7aFa0c8a0a.h0aFb.c0b7a0bFa0c8a0a.h0aFa.c0eFa0d8a0a.g0a7aFa.b0d7a0e8a0a.h0aFb0b8a0h8a0a.h0a7aFb0bFa0g8a0a.i0a7aFb"
      "0aFa0g8a0a.j0aFa8a7a0a7a0e8a0a.k0a8a7aFb0a7a8c0b.m0a7aFb0a8a7c0a.n0a8a7aFa0a7aFc0a.n0a8a7a0a7b8a7aFa0a.m0b7a0b7a8b7aFa0a.k0c8b0a8d7b0a.j0b8e0a8a0a7b0a"
      ".j0b8e0d7b0a.j0b8c0d.a0a7b0a.k0g.a0a8a0c.k0c8b0b.a0a7a0b.m0c8b7a0b7c0a.m0b7b8a0b7aFa7a0a.l0a8a7b8b0b8a7a0a.l0a8e0a.a0a8a7a0a.l0a8d0b.a0a8a7a0a.m0a8b0a"
      ".c0a8a7a0a.n0b.d0a8a0b.t0d.z.f" },
    { 32, 29, -8, 1,
      ".t0a.z.d0a8a.f0a.v0a8a0a.f8a0a.t0a8a0b.f0a8a0a.s0d.f0a8a0a.t0a7a8a.f0a8a0a.f0a.l0aFb0a.f0a8a0a.f0h.f0aFb.f0a8a0a.f0a7g0a.e0aFb.f8a0a.g0a8c0a8c7a0f7b0a"
      "Fd0c.g0d8a0bFb7a8aFd0cFg0a.i8a0a.a0a8aFb7f.a0b7cFc7a0a.h0b.b0aFc0e.c0a8b7b8aFa0a.m0c.i0b8bFa0b.z0a7aFb0aFa0a.x0a7d0aFa0a.w0d8b0a7a0a.v0c8d0a8a0a.v0b8d"
      "0c.v0b8d0c.w0b8b0c.y0c8b0b.z0d8b0a.z0d8a7a0a.z0b7b8b0a.y0a7b8c0a.x0a8e0a.y0a8d0a.z.a0d.d" },
    { 32, 31, 0, 0,
      ".j0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0b7aFa0g.s0a8a0a7a0bFa0f.s0a8a0a8a0f8a0a.t0a8a0a8a0bFa0a7aFa0aFa0a.l0a.f0a8a0b8a7a0b7aFb0a.f0h.g0a8a0d8a7aFb"
      "0a.e0a7g0a.g0h7b0f7a8c0a8c0a.f0a7a0b7aFb7aFf7a8a7aFb0b8a0d.f0a7a0a7aFc8aFa7e0a7aFb8a0a.a0a8a.h0a7a0a7aFa8a7b8a7a0f7aFb0a.b0b.h0a7a0a7c8b0b.f0c.m0a7a0a"
      "7bFa7a0a.x0c7bFa0a.x0c8b7b0a.x0d8c0b.w0e8c0a.x0e8c0a.x0e8b0a.y0d8b0a.x0e8a0b.w0a8a0c8a0b.w0a8b7b0c.x0a8d7a0a.z0a8e0a.z0a8d0a.z.a0b8b0a.z.c0b.u" },
    { 24, 32, 0, 0,
      ".k0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.l0l.l0j8a0a.l0j7a0a.l0j7a0a.l0j8a0a.l0l.m0c8a0b8b0b.o0h.p0c8a7a0b7a0a.n0a7aFa0a7aFa0aFb0a.n0a7b0aFb0aFb8a0a.m0a8a7a0a"
      "Fb0a8bFa0a.m0a7b0aFb0a8a7bFa0a.m0a7a0aFb0a7cFa0a.m0c7b0b7bFa0a.m0h7aFa0a.l0c8e0a7b0a.l0b8f0c.m0b8c0a8c0a.n0b8b0c8b0a.n0j.n0b8c0e.o0b8c0a8b0a.o0c8b0a8b"
      "0a.o0a8a7c0a.q0a8f.q0a8f0a.p0a8b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0b8a0a8a0a8a0a.o0h8a0a.m0j8a0a.l0j8a0a.l0a8a0j.l0a7a0h8a0a.l0a7a0j.l0a8a0h8a0a.l0i8a0b.m0j.o0h.o0a8a7a0a7aFa0c.o0a7b0aFa7a0a7aFa0a.m0a8a7b0a7aFa"
      "0a7b0a.m0aFa8b0a7b0a7a8a0a.l0a8aFa7a0b7b0a7a0b.l0a7c0b7b0a7a0a.m0a7b8a0b8b0d.l0aFa7a0h7a0a.k0a7b0d8b0b8a0a.l0g8b0aFa0a.m0f8b0b.n0c8a0c8a0b.n0c8a0c8a0b"
      ".n0j.n0a8c0c8a0a.o0a8c0b8b0a.r0a8a7c0a.r0a8e0a.p0a8f0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0l.l0j8a0a.l0j8a0a.l0j7a0a.l0j8a0a.l0l.m0j.o0h.p0a8a0a8b0b8a0a.n0a8a7a0a7a8a0a7b0a.n0a7a8a0a8a7a0a7c0a.m0a8a7a0a7b0a8a7a8a0a.m0b8a0a"
      "8a7a0b8a7b0a.m0a8a0a7a8a0b7a8a7a0a.m0c8a7a0b8a7b0a.m0h7b0a.l0c8c0c7b0a.l0c8b0f.m0d8a0c8a0a.n0g8a0b.n0j.n0g8a0b.o0e8c0a.o0c8a0a8c0a.o0a8b7a8a0a.q0a8e0a"
      ".q0a8f0a.p0a8b0d.h" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0l.l0a8a0j.l0l.l0a8a0j.l0l.l0l.m0j.o0h.o0a8a0b7a8a0a7a0a.o0a8b0a8a7a0a8a7a0a.m0a8c0a7a8a0a7b0a.m0a8a7a8a0a8a7a0a8a7a0a.l0a8a7a8a0b7a"
      "8a0a7a0b.l0a7a8a7a0b8b0a7a0a.m0a8a7a8a0b8b0d.l0a7b0h7a0a.k0a7b0h7a0a.l0g8a0c.n0c8a0c8a0b.n0f8a0c.n0c8a0c8a0b.n0j.n0a8a0a8a0c8a0a.o0a8c0b8a0b.r0b7a0a7a"
      "0a.r0a8a0a7a8b0a.p0a8f0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".k0f.q0h.o0j.m0l.l0l.l0j8a0a.l0l.l0l.l0j8a0a.l0l.m0h8a0a.o0h.p0c8b0b8a0a.n0b8a0a8b0a8b0a.n0a8a0c8a0a8c0a.m0b8a0a8a0b8c0a.m0e8a0b8c0a.m0a8a0a8a0c8b7a0a"
      ".m0d8a0b8a7a8a0a.m0h8a7a0a.l0i7a8a0a.l0k.m0j.n0j.n0d8a0a8a0c.n0j.o0c8a0e.o0d8a0d.o0c8a0b.q0c8a0a8a0a.q0b8a0a8a0a8a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFb0a.m8aFb0a.j0cFb0a.jFb0f.h8aFb0b8c0a.g0aFb0e8a0a.f0a7aFa0f8a0a.e0a7aFa0a7aFa0c8a0a.e0a7aFa0cFa0b8a0a.e0a7aFa0cFa0b8a0a.e0a7aFa0b7a0c8a0a.e0a7a"
      "Fa0a8a0c8a0a.f0a7aFa0c8b0a.g0a8b7a0d.i0a7bFa0a7b0a.h0a7bFa0aFb0a.h0b7b0aFb0a.h0a8a7b0aFb0a.h0a8a7b0aFb0a.i0a8a0b7a0b.i0c8c0b.h0c8d0a.h0c8b0a8a0a.h0c8b"
      "0a8a0b.g0c8b0a8a7a8a0a.f0c8b0b7a8a0a.f0d8a0b8b0a.g0c8b0a8a0a.h0d8b0a.j0d8a0a.k0b7b0b.j0a7b8b0a.i0a8d0a.i0a8d0a.k0a8b0a.m0b.e" },
    { 16, 37, 0, 0,
      ".l0d.k0aFc0a.k0aFb0a.l0b8a.g0fFb0a.f0a8c0bFc0a.e0a8a0eFa0b.e0a8a0f8a0a.f0a8a0c7aFa0a8a0b.e0a8a0b8a0c8a7a0a.e0a8a0b8a0c7b0a.e0a8a0c8a0b7b0a.f0a8a0c7a0a"
      "7b0a.g0a8a0c8a7b0a.h0d7a8b0a.h0b8a0a7aFa7a0a.h0a8b0a7b0b.h0b8a0a7aFb0a.h0a8b0a7bFa0a.i0a8a0a8a7b0a.h0h.h0d7a8a0b.f0f7a8a0b.d0hFb0b.c0a8b0b8a0d7a0b.c0a"
      "8b0a8b0c8b0b.c0a8b7a8a0c8b0b.d0a8c0d8b0b.e0c.a0c8a0b.j0b8b0b.i0a7a0a8a0b.i0a8a7b0c.i0a8b7b0b.j0a8e0a.j0a8d0a.k0a8b0a.m0b.g" },
    { 24, 18, 0, 0,
      ".a0k.l0a7aFd0a8e0a.k0aFc7a0g8a0a.k0bFa0i8a0b.mFb0f8a0c.l8aFb0e8a0c.l0aFb8a7aFa0b8a0c.l0a7aFa0bFa0b8a0a8a7a0a.k0a7aFb7a0b8a0b8a7a0a.l0a7aFa0d7a0a7b0a.l"
      "0a7aFa8a7aFc8a0f.i0a7b8aFd8a0b8d0a.i0a8aFa0a7aFa7a8c7a8c0a.j0b7c8a0a8b7a8c0a.k0e8a0c8c0a.l0k.n0f.s0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0d8a0a8c7a8b0a.j0i8a7a8c0a.h0a8e0aFa0b7a8d0a.g0a8a0e8a0aFa0b8d0a.g0h8a0a8a0e.g0j8a0b.k0j8a0a8a0a.j0h7aFa8a0a8a0b.h0aFa0f7a0bFa7a8a0a7a0a.g0aFb0e"
      "8a0cFa8b7a8a0a.g0bFa0e8a0aFa7a0a8a0a8a0a.i0a.a0eFb7a0c8a0a.k8aFe7a0b8c0a.k0b7d0a.a0a8b0a.n0d.c0b.h" },
    { 24, 21, 0, 3,
      ".n0f.q0a8f0a.o0a8a0f8a0a.m0j8a0a.k0k8a0a.j0b8b0gFb0a.h0bFa0a8a0a8a0e7a0a8a0a.g0a8aFa7b8a7c8b0b7a8a0a.g0a7b8a7a8a7a0aFa7a0aFa7a0a8a0a.g0a7aFa8a7a0c7a8a"
      "7c0d.g0aFc0d8c7aFc7a0a.g0aFb0a.a0g7aFc0a.h0b.c0b8a0a8a7a0a7aFb0a.m0b8b0c8b7a0a.n0c.b0a7aFb0a.s0a7aFb0a.s0a7aFb0a.s0aFb0a.s0aFc0a.t0aFb0a.u0b.e" },
    { 16, 27, 0, 5,
      ".d0f.i0a8f0a.g0a8a0f8a0a.e0j8a0a.d0a7a0hFa0a.d0c8b0b8b0c.d0cFa0aFb0aFa0c.d0a8a0aFb7bFb0a7a0a.d0cFf0c.e0a8a7aFd7a8a0a.f0b8a7d8a0a.f0aFb0a7a8c0a7a0b.c0a"
      "7aFc0aFb0bFc0a.b0a7a8a7aFa0aFb0a8a7b8aFa0a.a0a7b8a0b7b0aFa0a8aFb0a.a0b7a8a0b8b0a7a0b7aFb0a.a0a7aFc0a7a0a7a0a.a0a7aFa0a.a0aFc0b8a0dFb7a0a.b0d8a0d.a0aFa"
      "7a0a.b0c8b0d.b0b.c0c8b0b8a0a.g0c8b0c.h0a8a7a8b0a.j0a8a7c0a.i0a8e0a.i0a8d0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0eFi0a.h0a8e7aFa7cFc7a0a.g0a8a0e8a7a0cFa0c.g0a8a0i.b0a.j0h8a0b.m0g8aFb0a.m0c7aFa8a0a7aFb0a.m0b7a0bFa0b7a0a.o0a8a0b8a7a8a0b.p0dFa0a7a0a.m0a.a0a8a"
      "Fb7aFa7a0a.m0a8a0b8a7aFb7b0a.l0a8c0a7b0b8a0a.m0a8b0c8c0b.n0a8b0b8a0b8a0a.p0h.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a8c0e.o0f8c0a.l0b8a0a8c0d8a0a.j0h8a0aFb0b.i0j8a0aFa0b.i0j8a0aFa0b.i0b7aFa0f8a0aFb0a.h0b8a0bFa0e8a0aFb0a.g0a8a0dFa0e8aFa0a7a0a.f0a8a0e7a0d8a0b.a"
      "0b.f0a8a0b7a0a8a0a8d0a.k0a8b0a8a7a0f.l0a8c7aFb7a8aFa8a0a.m0a8b0a7a8b7a0b.o0h.i" },
    { 24, 21, 0, 3,
      ".d0f.q0b8a0a8c0a.o0gFa8a0a.m0iFa8a0a.l0j8a0b.k0a7aFa0f8a7a8a0b.j0cFa0c8c0a8a0aFa0b.i0bFa0b8b7b0a8a7a8aFb0a.i0c7aFa0a8aFa7a0a7a8a7aFb0a.h0e7cFa0c7bFa7a"
      "0a.g0a7aFc0a8a7b0dFc0a.g0aFc7b0a7a8b0b.a0aFb0a.g0a7b8a0a7a0b8b0a.c0b.h0a8aFb0e8a0a.m0a7aFb0a.b0c.n0a8aFb0a.s0a8a7a0b.t0bFa0a.t0aFc0a.s0aFb0a.u0b.q" },
    { 16, 27, 0, 5,
      ".f0f.i0a8f0a.g0a8a0f8a0a.e0j8a0a.d0a7a0hFa0a.d0c8b0b8b0c.d0cFa0aFb0aFa0c.d0a8a0aFb7bFb0aFa0a.d0cFf0a8a0a.e0a8a7aFd7a8a0a.g0a8a7d8a0b.e0b7a0a8c7a0a7aFa"
      "0a.c0a7aFb0b7aFa0aFd0a.a0a8bFc0aFb0aFa7a8a7a0a.a0a7aFa7a0aFa0a7b0b8a7aFa0c8aFa0b7a0a8b0b7aFb0b7aFa0a.a0a7a0a7a0aFc7a0a.a0a7aFb0b8a0a8a0bFc0a.a0a7aFa0k"
      ".c0b.a0c8a0c8b0a.f0b8b0c8b0a.g0f8b0a.j0c7b0a.j0a8a7b8a0a.j0a8e0a.j0a8d0a.k0d.b" },
    { 24, 29, 0, 3,
      ".j0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b0a7aFa0e8a0c.i0a8a0a7a0bFa0b8c0a7a0a.i0a8a0a8a0e7a8a0aFb0a.i0a8a0a8a0bFa0aFa0a7aFa0bFa.i0a8a0b8a7a0bFd0c.j0a"
      "8a0d8aFb7c0b.k0dFb8a7b0b7a0a.k0a8a0aFa8aFb0b.a0a7a0a.k0a7a0a7a8b0a.c0a7a0a.k0a7a0a7bFb0a.b0a7a0a.k0a8a0aFc0a.c0a7a0a.k0a8a0g.a0a7a0a.l0b7a8bFa8b0b7a0a"
      ".l0a8a0bFa7a8c0a7a0a.m0f8b0a7a0a.n0e8b0a7a0a.p0f7a0a.p0a8a7b0b7a0a.p0a8a7c0a7a0a.p0a8c7b8a0a.q0a8e0a.r0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8b0a7aFa0e8a0d.h0a8a0a7a0bFa0b8c.a0a7a0a.h0a8a0a8a0e7a8a0a.aFb0a.h0a8a0a8a0bFa0aFa0aFa7aFa0bFa.h0a8a0b8a7a0bFb"
      "7aFb0c.i0a8a0d8a7bFb7b0b.j0eFc8a7a0b7a0a.k0a8a7a0aFa7a8a0b.a0a7a0a.l0a7a0a7b0b.b0a7a0a.l0a8a0a7a8a7a0d7a0a.l0a8a0a7a8b0a8b0a7a0a.l0a8a0e8c0b.m0a7a8aFa"
      "0c8b0b.m0g8b0b.n0a8a0d8a0a7a0a.o0c7a8a0b7a0a.p0a8a7c0a7a0a.p0a8f0a.p0a8f0a.q0h.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".h0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.j0c8a0e7aFa0b8a0a.i0a7a0f8a0bFa0a8a0a.i0aFb0a8b0eFa0a8a0a.iFa0bFa7a0aFa7a8a0b7a0a8a0a.i0cFd7a0a8a7a0b8a0a.i0b7cFb"
      "8a0d8a0a.j0a7a0b7b8aFc0aFa0a.k0a7a0a.a0b7b8aFa0aFa0a.k0a7a0a.c0a8b7a0aFa0a.k0a7a0a.b0a7d0aFa0a.k0a7a0a.c0a7bFa0aFa0a.k0a7a0a.a0c7bFa0a7a0a.k0a7a0d8e0a"
      ".l0a7a0c8c0a8b0a.l0a7a0c8a0e.m0a7a0c8b0c.n0a7a0d8a0a.p0a7a0b8a7b0a.p0a7a0a8a7b8a0a.p0a8f0a.p0a8e0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".i0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.i0d8a0e7aFa0b8a0a.h0a7a0a.a0e8a0bFa0a8a0a.h0aFb.a0a7a8a0eFa0a8a0a.hFa0bFa7a8a0aFa7a8a0b7a0a8a0a.h0cFe7a0a8a7a0b8a"
      "0a.h0b7bFd7a0d8a0a.i0a7a0b7bFa8aFa0e.j0a7a0a.a0b8a7aFb0a7a0a.k0a7a0a.b0b7bFa0b.l0a7a0d7a8a7a0aFa0a.l0a7a0a8eFa0aFa0a.l0c8b0a8a0a8a0a7a0a.l0c8b0b8c0a.m"
      "0d8a0c8b0a.m0a7a0h.n0a7a0c7a0c.o0a7a0a8a7b8a0a.p0a8f0a.p0a8f0a.o0h.p0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".k0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0c7aFa0c8a0a.l0a8a0b8a0bFa0b8a0a.m0fFa0b8a0a.l0bFa7a8a0b7a0b8a0a.b0b.i0aFa7a0a8a7a0c8a0c7aFa.i0a7b0e8a0bFa0a"
      "8a7a.h0kFa8a0a8b.c0e7bFb0a7aFb7a0aFa7a0a.a0b.b0aFd8aFe0aFc0a8a0a.e0aFb7d8a7bFb0aFb0aFa0a.f0aFa7a0e8a7bFa0aFb0b.h0b.e0a7bFa0aFb0b.o0a7b0aFc0a.p0a8b0a7b"
      "0b.p0h.o0d8c0b.n0c8d0b8a0a.l0d8c0c8a0a.l0c8c0c8b0a.k0d8a0e8b0b.j0c8b0b.a0d8b0a.h0d8b0a.c0c7a0a8b0a.e0h.d0a8a7c8b0a.c0a8b7c8b0a.c0a8g0a.b0a8h0a.c0a8e0b"
      ".c0a8h0a.m" },
    { 24, 30, 0, 2,
      ".f0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.l0a8a0d7aFa0c8a0a.k0e8a0bFa0b8a0a.l0a8a0eFa0b8a0a.k0aFa0aFa7a8a0b7a0b8a0a.l0aFb7a0a8a7a0c8a0a.l0aFb7a0e8a0a.m0a7b"
      "0g.o0c7bFb7a0a.p0a7a8aFd0a.q0a8c7a0aFa0a.m0dFc8a0aFa0a.l0aFg0aFa0b.l0a7b8a7b0b7b0aFa0a.l0e7a0f.p0d8b0b.o0c8d0c.m0c8d0b8a0a.m0c8b0d8a0a.l0c8b0d8c0a.k0j"
      "8a0a8a0a.i0d8a0b.a0e8b0c.f0d8a0b.b0f7a8b0a.d0g.e0a8a7c8b0a.c0a8b7c8b0a.c0a8f0b.b0a8h0a.c0a8e0b.c0a8h0a.m" },
    { 32, 28, -8, 4,
      ".k0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.t0a8a0e7aFa0b8a0a.s0f8a0bFa0a8a0a.t0a7a8a0eFa0a8a0a.s0aFb0aFa0a8a0b7a0a8a0a.t0aFc7a0a8a7a0b8a0a.t0aFc7a0d8a0a.p0f"
      "7c0i.k0cFc8aFb0c7a0a7bFd7a0a.i0aFd7c8a7b0a7a8a0a7aFd7a8aFa0a.h0aFa7a8a7a0h7b0a7a0c8aFc0a.h0d.g0b8a7a0a8a7a8a0a7aFb0a.u0a8a7a0a7c0a7aFa0a.v0b7a0a7a0aFb"
      "7a0a.v0d8a0a7aFb0a.u0c8d0bFa0a.t0c8d0a8a0b.t0d8b0c8a0a8a0b.r0d8a0e8d0b.p0l8a0a7a8a0a.p0d8a0a.a0d7b8b0a.o0g.c0a8e0a.n0a8b7c8b0a.a0a8e0a.n0a8h0a.b0a8c0a"
      ".o0a8h0a.l" },
    { 24, 30, 0, 2,
      ".g0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0a7aFa0h.k0a8a7a0bFa0g.h0b.a0a8b0e8b0b.iFb0b8b0bFa0a7aFa0a8aFa0a.h7b0b8a0a8a7a0b7aFc0a.i8b0a.a0a8a0d7aFc0a.i"
      "0a7a8a0h8a7b0b.h0a7bFa8a7aFb0a7aFb7a0aFa7a0e.d0a7aFa8aFc0aFd0a7aFb8aFc0a.d0a7b8a7bFa0aFc0b7a8a7cFb0a.d0c7c0aFc7a0f7aFa0a.g0a7c0aFc0a.e0b.i0a7b0aFc0a.p"
      "0a7c0a7aFa0a.p0a8a7b0a8b0a.p0d8d0a.n0f8d0a.m0g8d0a.l0c8a0e8b0a.i0f8b0e8b0a.g0a8b0c8b0a.a0e8b0a.f0a8b0a8c0a.c0d8b0a.f0a8b7c0a.d0d8b0a.g0a8e0a.b0a8b7d8a"
      "0a.g0a8d0a.b0a8h0a.n0a8h0a.b" },
    { 24, 30, 0, 2,
      ".l0f.q0a8f0a.o0a8a0f8a0a.m0a8a0h8a0a.k0a8a0b7aFa0g.k0a8a0a7a0bFa0f.k0a8a0a8a0f8a0a.l0a8a0a8a0d7aFa0aFa0a.k0a8a0c7aFb0aFb0a.m0a8a0b8a7aFa0aFb0a.m0c7a8b"
      "0b7b0a.m0a8a0aFa7a0a7a0c.m0a8b7aFa0aFb0a.o0a8a7aFb0aFb0b.n0a8a7aFb0aFa0aFb0a.m0b7b0aFb0a7aFa0a.n0a8a0bFb0c.o0d7b0a.p0f8b0a.o0f8c0a.m0h8b0a.m0h8c0a.k0d"
      "8a0d8c0a.h0g8b0c8c0a.g0a8b0d8b0e8b0b.f0a8a7a0b8b0b.b0c8c0a.f0a8b7c0a.d0c8c0a.g0a8e0a.b0a8b7d8a0a.g0a8d0a.b0a8h0a.n0a8h0a.b" },
    { 32, 27, 0, 5,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0d7aFa0e.s0a8a0c7a0bFa8c0a.s0a8a0c8a0c8a0b.t0a8a0c8a0bFa7aFa0a.t0f8a7a0a7aFa0a.q0l7b0a.o0bFa8a7a0a8a7bFa0aFb"
      "7a8b0c.l0aFb8a7a0a8a7b0bFf8aFa7a0e.g0a7b8b0a7b0aFb7e8a7aFd7aFb0a.g0d8a7b0a7c0f7d8aFb0a.j0a7b0a8a7b8a0a.e0e7aFa0a.i0b7b0a7b8a0a.k0b.j0c8a0a7a0a8a0a.w0f"
      "8c0a.u0h8c0a.q0l8c0a.n0h8b0d8c0a.m0a8b0b8a0a8c0a.a0c8c0a.m0a8b0c8a0c.b0c8b0a.n0a8b7b8a0a.d0c8c0a.o0a8e0a.b0a8b7d8a0a.o0a8d0a.b0a8h0a.v0a8h0a.j" },
    { 24, 32, 0, 0,
      ".k0g.p0a8g0a.n0a8a0g8a0a.a0a.j0a8a0e7aFa0b8a0aFa0a.i0f8a0bFa0a8a0a7a0a.j0a8a0fFa0a8a0a7a0a.i0aFa0aFa7a0a8a0b7a0a8a0aFa0a.j0aFb7a0b8a7a0b8a0aFa0a.j0aFb"
      "7a0e8a0aFa0a.k0a8b7a0f7b0a.l0a8aFa0b7b8a7b0a.m0a7a0a7aFd0b.n0b7a8aFd0a.n0a7a0a8a0a8a7b0a.n0b8a0b7aFc0a.m0a7cFe7a0a.m0a7aFb0f.o0f8c0a.m0h8b0b.l0d8a0c8c"
      "0a.k0d8b0d8b0a.k0d8a0e8c0a.j0d8a0a.a0d8b0a.j0f.a0d8b0b.j0d7a0a.a0c8c7a0a.i0d7a8a0a.a0c8b7a8a0a.i0a8a7a8b0a.a0d8a7a8a0a.i0a8d0a.b0d8b0a.i0a8c0a.c0a8e0a"
      ".j0c.d0a8e0a.q0a8d0a.s0d.c" },
    { 24, 31, 0, 1,
      ".h0g.p0a8g0a.n0a8a0g8a0a.l0a8a0e7aFa0b8a0a.k0f8a0bFa0a8a0a.l0a7a8a0eFa0a8a0a.k0aFa8a0aFa0a8a0b7a0a8a0a.l0aFc7a0a8a7a0b8a0a.l0aFc7a0d8a0a.m0a7c0g.k0d8a"
      "Fa7cFa0a7aFa0c.f0b7a8aFb0b7aFb0aFf0c.b0a7bFb8a7a0a8a0a7aFa0aFd7a8aFb7a0b7aFa0f8a0a7aFa0a7aFa0c7bFb0bFb0a.e0b7aFb0a7a8a0a.a0bFb0b7a0b.e0a8a0a7aFa0c.d0b"
      ".b0b.f0a8a0a7c0a7a0a.o0a8a0a8c0aFa8a0b.m0g8b0a.m0e8a0b8c0a.l0d8a0d8b0a.k0d8b0e8b0c.h0d8a0a.a0f8b7a0a.g0d8a0a.b0g8a0a.g0d8a0a.c0f7a0a.h0d7a0a.d0d7a0a.h"
      "0d7a0a.d0a8d0a.h0a8b7a8a0a.d0a8c0a.i0a8d0a.e0c.j0a8c0a.t0c.l" },
    { 24, 32, 0, 0,
      ".g0g.p0a8g0a.i0c.b0a8a0g8a0a.h7aFb0b8a0a7aFa0f8a0a.gFc0b8a7a0bFa0g.g7aFa0a7a0a8b0e8c0a.h0e8b0bFa0a7aFa0a7aFa0a.g7a0b.a0a8a0a8a7a0b7aFc0g.b0a7aFa0a.a8a"
      "0e7aFc0a8aFe0a.a0aFc0b8a0e7c0a8a7bFa7aFb0a.a0a7aFb8a0e7aFa8b0gFa0a.a0a7b8bFb7a0aFc0a7a0a.f0a.c0a8a7aFe0aFb0a7a0a.k0b7cFb0aFb0aFa0a.m0b7bFa0aFb0aFa0a.o"
      "0a8a7a0aFb0aFa0a.o0a8a7a0aFb0a7a0a.o0a7b0a7b8c0a.n0d8f0a.l0d8g0a.l0d8b0b8d0a.j0e8a0d8c0a.j0e8a0e8b0a.i0e8b0a.a0c8b0a.h0a8a0d8a0a.a0a8a0b8a0a.h0a8a7a0c"
      "8a0a.a0a8a7a0d.h0a8a7a0e.a0a8a7b8a0a.i0a8a7c8a0a.b0a8e0a.h0a8e0a.c0a8d0a.i0a8d0a.d0a8c0a.i0a8d0a.e0c.k0d.p" },
    { 32, 30, 0, 2,
      ".l0g.x0a8g0a.v0a8a0g8a0a.t0a8a0a7aFa0f8a0a.s0a8a7a0bFa0g.s0a8b0e8b0b.t0a8b0bFa0a7aFa0a8aFa0a.s0a8a0a8a7a0b7aFc0a.s0b8a0e7aFc0a.r0a8a7b0f7c0a.q0a8a7b0a"
      "8b7dFa0l.i0a7a0a8a7aFg8aFj0a.i0b7aFb8aFa7c8aFf7bFb0a.j0a8a7aFb0a8a0c8a7e0e.k0a7b0bFb0b.a0f.o0d8a7c8b0a.s0e8h0a.p0e8d0d8c0a.n0a8a0c8c0g8b0a.m0a8a7a0b8c"
      "0b.c0d8b0a.l0a8a7a0e.f0d8a0a.l0a8a7b8a0b.h0c8b0a.k0a8d0a.j0c8a0a.k0a8d0a.i0a8a7a0c.l0d.j0a8a7b8a0a.z.a0a8d0a.z0a8d0a.z.a0a8c0a.z.b0c.z.p" },
    { 24, 34, 0, 0,
      ".f0b.u0a7aFa0a.b0f.l0aFa0b.a0a8f0a.k0aFb0b8a0f8a0a.j0a7aFa0k.j0a8a7a0a7a0hFa0a.i0a7aFa0l.i0aFb0c8b0b8b0c.i0aFb0a8a0aFa0aFb0aFa0aFa0a.j0aFb0bFb7bFb0c.j"
      "0aFb0a7aFf0b.l0a8a7a0a7aFd7a0a.n0a7aFa0a8b7a0c.n0a7aFa0a7aFb0a7aFa0b.l0a7aFa0aFc0aFd0a.k0a7b0aFc0a7bFa8aFa0a.j0a7b0aFc0a7a0a8a7aFb0a.i0a7b0aFc0b.a0a8a"
      "7aFa0a.i0b7a0a7bFa0b.a0a7aFc0a.h0d8d0a.b0bFb0a.h0c8f0a.b0a7aFa0a.h0c8b0b8c0a.b0b.h0c8b0d8c0a.k0c8b0a.a0c8b0a.k0b8c0a.b0c8b0a.j0b8b0b.b0c8b0a.j0b8b0b.c"
      "0b8b0a.j0b8b0a.c0a8b7b8a0a.i0f.c0a8d0a.i0a8a7b8a0a.d0a8c0a.i0a8d0a.e0c.j0a8d0a.r0a8c0a.t0c.m" },
    { 32, 29, 0, 2,
      ".l0f.y0a8f0a.w0a8a0f8a0a.v0j.u0a7a0hFa0a.t0l.t0c8b0b8b0c.t0a8a0aFa0aFb0aFa0aFa0g.o0bFb7bFb0c7aFb7aFb0a.n0a7aFf0aFb8a7b0a7bFa0a.n0a7aFd7a0aFa7b8a0eFa0a"
      ".l0a7a8b0a7b8a0a7b0b.e0a.m0a7aFb0aFa7b0a7a0a.u0a7aFb0aFb7a0a7a0a.u0a8c0aFc0a7a0a.u0a7aFb0a7aFa7a0a7a8a0a.u7aFa7a0a8f0b.t0a7aFa0a8b0a8d0a.t0a7a0b8a0c8c"
      "0b.r0b8aFb0e8c0a.r0c7aFa7a0e8c0a.q0c7a0c.b0c8b7a0a.p0b8a0b.e0c8a7a0a.p0c8a0a.e0a8a7b8a0a.p0a8a0a8a0a.e0a8d0a.o0a8b7b0a.e0a8c0a.p0a8d0a.f0c.r0a8c0a.z.b"
      "0c.r" },
    { 24, 32, 8, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.b0c.h0a8a0h8a0bFb0b.g0a8a0e7aFa0b8a0aFc0a.g0a8b0c8a0bFa0a8a0a8a7aFa0a.h0a7a8a0eFa0a8a0a7aFa0b.g0aFa8a0aFa7a8a0b7a0a8a0a7aFa0a"
      ".d0a.d0aFc7a0a8a7a0b8a7aFb0a.c0aFa0b.b0aFc7a0d8a0aFb0a.d0aFb7a0a.a0a7c0f7aFa0b.d0aFc0d7a0b7aFb0aFb0b.e0a7b0a7aFa7aFc0bFb0a7aFa0a.g0a8bFb7aFc0bFb0c.i0a"
      "7aFa8a7cFa0a7aFa0b.l0c8b7a0bFb0a.o8a7c0aFc0a.n0b8b0a7aFb0a.n0e8b0b.n0d8d0b.n0c8d0b.n0c8a0a8a0b.p0c8b0b.q0d8b0a.r0c8b0a.r0d7a0a.r0a8a7c8a0a.p0a8f0a.p0a"
      "8e0a.q0a8c0b.s0c.z.o" },
    { 24, 31, 0, 1,
      ".l0a.f0a.o0a8a.f8a0a.m0a8a0a.f0a8a0a.l0a8a0a.f0b8a0a.k0a8a0a.fFa0a8a0a.l0a8a.fFa0a8a0a.k0aFa0a.f7a0a8a0a.l0aFa.f0b8a0a.k0bFa.a0d.a0a8a0a.e0i7a0aFd0c.e"
      "0a7aFg0cFe7aFa0a.c0a7aFd7e0c7cFa8aFb0a.c0cFa0g.b0a8c7a0aFa0a.f0a.j0b8b0aFa0a.r0cFc0a.p0a7a0a7bFb0a.o0c8c7aFa0a.n0c8d0a8a0a.n0b8c0d.n0c8b0d.o0c8b0b.q0g"
      ".r0d8b0a.r0d8a7a0a.r0b7c8a0a.q0a8e0a.p0a8e0a.q0a8d0a.s0d.z.z" },
    { 32, 32, -8, 0,
      ".p0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.o0b.b0a8a0b7aFa0g.b0a.k0aFb0a.a0a8a0a7a0bFa0f.a0aFa0a.j0aFb0a.a0a8a0a8a0f8a0a.b0aFa0a.j0aFb0a.a0a8a0a8a0bFa0a7aFa"
      "0aFa0a.a0aFa0a.j0a7aFa0a.a0a8a0b8a7a0b7aFb0a.c0a.l0a8aFa0a.a0a8a0d8a7aFb0a.p0a7aFb0a.a0f7c0a.q0a7aFb0c8a0b7a0c.s0a7aFc7aFa7a0bFc0a.s0a7aFb7bFb0bFc.t0b"
      "7a8a7cFa0aFc.v0d7aFa0bFb0a.w0a8a7bFa0aFb7a0a.w0a7bFa0a7b8a0a.w0a8a0c8c0a.w0a8aFa8a0b8c0a.w0a7a0d8b0a.x0f8b0a.z0c8b0a.z0c8b0a.z0c8a0b.y0c8a0b.y0a8b7b0b"
      ".y0a8c7a8a0a.z0a8e0a.z0a8d0a.z.a0d.z.k" },
    { 32, 32, 8, 0,
      ".i0f.y0a8f0a.w0a8a0f8a0a.u0a8a0h8a0a.s0a8a0b7aFa0g.s0a8a0a7a0bFa0f.s0a8a0a8a0f8a0a.t0a8a0a8a0bFa0a7aFa0aFa0a.s0a8a0b8a7a0b7aFb0a.u0a8a0d8a7aFb0a.u0h7b"
      "0k.j0a7b0bFd7aFl0a.i0a7a0bFd7aFd7fFb0a.i0a7a0bFa8aFa7b8a7d0h.j0a7a0aFb7a8b0g.p0a7a0b7d0b.v0a7a0a7e0a.w0a8a0a7d0a.x0h.x0b7aFa7a8b0b.x0bFa0a8d0a.w0a8a0c"
      "8d0a.v0b8a0c8c0a.v0g8b0a.v0a8a0d8b0a.x0b8a0a8b0a.y0a8b7b0a.z0a8c7a8a0a.z0a8e0a.z0a8d0a.z.a0d.z.z" },
    { 24, 32, 0, 0,
      ".h0f.q0a8f0a.l0b.a0a8a0f8a0a.j0aFb0b7b0f8a0a.h0aFc0a8a0bFa0e8a0a.b0a.e0a7aFa0b8a0bFa0e8a0a.a0aFa0a.e0b7a0a7a0g7a0a.b0aFa0a.e0a7aFa0bFa0c7aFa0a8a.c0aFa"
      "0a.f7aFb0eFd0a.c0a.g0a7aFa0d7aFc0a.l0a7aFb0d7c0a.m0a7aFb8b0a8a0c.n0a7aFa7b0b7aFa7a0a.m0a8a7aFc0b7aFa0b.m0a7cFb0bFb0a.n0c7aFb0aFb0a.o0a7bFb0aFb0b.o0a7b"
      "Fa0a7b8a0a.o0a7a0c8c0a.o0a8aFa8a0b8c0a.o0aFa0d8b0a.p0a.a0c8c0a.r0c8b0a.r0c8b0a.r0c8a0b.q0c8a0b.q0a8a7c0b.q0a8b7c0a.r0a8e0a.r0a8d0a.s0d.z.c" },
    { 24, 29, 0, 3,
      ".g0f.q0a8f0a.e0a.i0a8a0f8a0a.c0aFa0a.g0b7b0f8a0a.b0aFa0a.g0a8a0bFa0e8a0a.b0aFa0a.g0a8a0bFa0e8a0a.c0a.h0a7a0f8a7a0a.m0bFa0c7aFa0a8a.o0eFd0a.o0c7aFc0b.o"
      "0d7c0bFa.n0a7b0eFa0a.m0a7aFc7a0b7aFa0a.m0a8a7aFa7bFa0bFb0b.k0a7aFa8a0a8aFb0a7aFb0a.k0a7aFb0b7aFa0b7a8b0a.j0a7aFb0b7c0b8c0a.i0a7aFb0c7a0d8b0a.j0a7aFa0a"
      ".a0a8aFa8a0c8b0a.i0a7aFa0a.b0aFa0d8b0a.i0a7b0a.d8a0c8a0a.j0a7aFb0a.b0f.l0aFb0a.a0e8a0a.l0a7aFa0b8b7b0b.m0a7a0a.a0a8c7b0a.n0a.c0a8e0a.r0a8d0a.s0d.z.d" },
    { 24, 32, 8, 0,
      ".j0f.q0a8f0a.o0a8a0f8a0a.b0c.h0j8a0bFb0b.g0f8a7aFa0b8a0aFc0a.g0e7a0cFa0a8a0a8a7aFa0a.h0a8a0b8a0cFa0a8a0a7aFa0b.h0bFa0e7a0a8a0a7aFa0a.d0a.d0aFc0b8a7a0b"
      "8a7aFb0a.c0aFa0b.c0aFa7b0fFb0a.d0aFb7a0a.b0a7c0eFa8a0b.d0aFc0d8b0b8a7b0aFa0b.e0a7b0a7aFb8a7aFa7a0a7aFb0aFa0a.g0a8bFb8a7aFb0b7aFa0c.i0a7aFa0a7d0a7aFb0a"
      ".l0c8c0b7aFa0a.o8a7b0b7aFb0a.n0b8a0b7aFb0a.n0e8c0a.n0d8e0a.n0c8d0b.n0c8a0a8a0b.p0c8b0b.q0c8c0a.r0b8c0a.r0c8a7a0a.r0a7d8a0a.p0a8b7b8b0a.p0a8e0a.q0a8c0b"
      ".s0c.z.o" },
    { 24, 29, 8, 3,
      ".k0f.k0a.e0a8f0a.i0aFa0a.c0a8a0f8a0a.h0aFb0a.a0j8a0a.g0aFb0a.a0f8a7aFa0b8a0a.g0aFa0a.a0e7a0cFa0a8a0a.g0a7aFa0a.a0a8a0b8a0cFa0a8a0a.g0a7aFb0cFa0e7a0a8a"
      "0a.g0bFc0aFc0b8a7a0b8a0a.h0a7aFa8b0aFa7b0f.i0b8a7aFa7a0a8a7a0e.k0a7aFc0aFb7a0a7a0a.l0a7bFb0aFc0aFa7a0a.l0a7aFa0b7aFa0b7aFa0a.l0a7a0b7b0b7b8a0a.l0c7b8a"
      "0a8a0a8aFa0a.j0d7b8a0c7aFb0a.i0c8d0dFc0a.h0c8e0b.a0aFb0a.i0c8c0c.b0a7aFa0a.j0c8a0c.c0a7aFa0a.k0b8c0a.b0a7aFb0a.k0d7a0a.b0a7aFa0a.l0a7d8a0a.a0a7aFa0a.k"
      "0a8b7b8b0a.b0aFa0a.k0a8e0a.d0a.l0a8c0b.s0c.z.n" },
    // ---- skin 9: Vorticon elite (Paso K4-75d: from the Vorticons levels of NetKeen) ----
    { 24, 32, 0, 0,
      ".z.g0d.a0b.o0c5aDb0a3a0a.o0a3bDc5a0a.q0a5aEa1aDaEa1a0a.o0a5aDf3a0b.m0a5aDc3c0b8a0a.l0a5aDa3e0d.l0a1a3i0a.m0a3d4d0a.n0b3a0b3c0a.o0a1c9a0c.o0a1b9cEa1a0a"
      ".o0a1a9cEc9a0a.m0a1a9a1a9a0a9d0a.m0a1b9a0a1aEc9a0a.m0a1a9b0a1a9d0a.m0a1a9a0a8a1a9d0a.m0a1b9a1a5aDc5a.n0a1b9b1a5aDb3a0a.n0a1b3b5c0a3a0a.m0b3d0a9a0aFa0a"
      ".m0a1a0aFa8aFa0a9a0b.n0a1b0a9a0b9a0a.o0a1c9b0a9a0a.p0a1a9c0a9a0a.p0a1b9b0a9a0b.o0a1a9c0bDa5a0c.l0a1b9a0bDb5a3a7b0a.l0bDb5a0b3b0aFa0a.k0a3a5aDb5a3a7b0a"
      ".n0a1a3a5aDa5a3a0a.a0a.f" },
    { 24, 30, 0, 1,
      ".z.k0c.a0b.q0a3b0d.r0a3b5aDb0a.p0a5a0a5aDaEa1aDa0a.n0a5bDf0c.l0a5aDd3d0a8a0a.k0a5aDb3f0c.k0a5b3i0a.l0a1a3d4d0a.l0e3e0a.m0a1c9a1a0d.m0a1b9cEa1a9a0a.n0a"
      "1a9cEc9a0a.m0a1a9a1a0a1a9d0a.m0a1b9a0a1aEc0b.m0a1a9a1a0b9b0a3a0a.m0a1b9a1a9a0c3a0a.m0b1c3c0b.n0d1a3c0a.o0a1a0a1a0aFa7aFa0b.n0b1a0a1a0c9b0a.l0a1a3a0a1b"
      "9e0a.l0a5aDa8a1a9a1a9c0a.m0aDc8a1a9b0b.l0c1a5b0d.m0a1a3a8a0a3c0a.o0a3bDa0bFa3a0a.o0a5aDb0aFa7a0a.q0a5aDa3a0bFa0a.j" },
    { 24, 30, 0, 2,
      ".z.j0c.a0b.q0a3c0a3a0b.q0a1a3a0a5aDb0a.o0a5a0a5aDaEa1aDaEa0a.n0a5bDf5a0b.l0a5aDd3c0a8a0a.l0a5aDa3f0b3a.l0a5a3i0a.m0a1a3d4c0a.l0e3e0a.k0b1a9a1a9b1a0d.j"
      "0b1b9a1a9cEa1a0c.i0a1a9a1a9a1a9cEc3c0a.h0a1b9a8a0a1a9eFa8a3a0a.h0a1a9a0a8a0a1a9bEc0a8aFa0a.h0a1a0f9d0c.j0a3cBa0a5aDa9b1a0a.l0aFa8aFa0a5bDc0a.n0c1b5bDa"
      "0a.k0e1d9b0b.j0a1a3a1c0a1b9a1a9c0a.i0a3a5aDa1b0b1b9a1a9c0a.h0a5aDb0a1b0b1b9d0a.i0aDb5a0b.b0a1b9c0a.j0a3b1a0a.b0a1a9c0a.j0aFa7a3a0a.c0a1b9b0a.k0c.d0a1a"
      "Db5a0c.o0a3a5aDb5a3a7b0a.n0a1a3a5aDa5a3a0aFa0a.d" },
    { 24, 32, 0, 0,
      ".m0a.t0c3a0a.r0a3b0d.r0a3b5aDb0a.p0a5a0a5aDaEa1aDa0a.n0a5bDf0c.l0a5aDd3d0a8a0a.k0a5aDb3f0c.k0a5b3i0a.l0a1a3d4d0a.l0d3f0a.l0a1c9a1a0e.l0a1b9dEa9a0a.n0a"
      "1a9dEc0a.m0a1b9a0a9e0a.m0a1a9a1a0a1a9aEc0a.m0a1b9a0a1a9c0a.n0a1a9a1a8a0a1a9b0a.n0a1b9b0c9a0a.o0a1c3c0a.p0c1a3c0a.p0a5a0bFa7aFa0b.o0b1b0c9a0a.l0d1b9a1a"
      "9c0a.k0a1a3a0b1c9c0a.l0a3a5a0a1b9c0b.n0b1b9a1a9a0a.o0a1a0a1c9a0a.p0a3a5aDa9a1a0a.q0a1aDc0a7a0a.q0aDa5b3aFb0a.q0a5a3b0aFa0a.m" },
    { 24, 29, 0, 2,
      ".z.i0d.s0a3a0a3b0b.q0c1a3aDb0a.o0b5b0aDbEa0a.o0a5bDf0c.l0a5aDe3d0b.k0a5aDc3f0b.k0a5bDa3h0a.l0a1a3e4c0a.j0h1a3c0a.i0b8a1b8b1a9a1a0eFa0a.f0a8a1h9b1a0a9a"
      "3b0a.f0a8a1a0b1d9a1a9b0a1a9a3aFa0a.f0a8a1a0a8a1d9a1a9a1a9a1a0b.h0c8a1c0a1e0a.k0b5a1c9a0e.m0a5c1bDa0a.p0a5bDa5aDb0a.p0a5a1bDa5a0a.q0a1c5a8a1a0a.m0c1b9a"
      "1a0a1a9b0a.k0a1a0a1d9a0a1b9b0a.i0a1a3a0a1a9a1a9b1b9c0a.i0aDc9a1a9a0b1c9b0a.i0a5aDa5a3a0b.a0a1b9a1a9a0b.i0a5a3b0a.b0c1a9a0a1a3a0a.i0aFa7a0a.b0a3a5aDc5a"
      "3a7a0a.i0b.d1a3aDb5a3a.aFa0a.c" },
    { 24, 31, 0, 0,
      ".z.e0b.a0b.r0a3b0d.r0a3b5aDb0a.p0a5a0a5aDaEa1aDa0c.m0a5aDf3a0a8a0a.l0a5aDd3c0c.l0a5aDb3g0d.j0a5a3d0e9a3b0a.g0d1a3b4b0c9a1a3c0a.d0b1d8a0a1a3c0dFa8aFa0a"
      ".c0a1b9a1a9c1a0d.d0c.c0a1b9a1a9dEc1a0a.j0a1a9a1a0a1a9g0a.i0a1a9a1a0a.a1b9bEc9a0a.i0a1b9a8a.a0a1a9f0a.i0a1a9a1b0c1a9bDc5a0a.i0a1a9a3b0a5aDg9a0a.h0a3b8a"
      "Fa0a5bDf9a0a.h0aFa8a0b1c5bDc9c0a.h0b.a0a1b9c0a5a1a9c0a.j0a1b9d0b1a9c0a.j0a1a9a1a9b0a.a0a9d0a.h0c9a1a9b0a.a0b1a9b0a.h0a1a3a0a1a9b0a.a0a1a0a1a9b0a.h0a5b"
      "1a9a1a9a0a.a0a3aDb0b.i0aDc1a0b.b0a5aDb5a3a0a.h0a5aDb5a3a0a.c0aDa5a3aFa0a.i0a5a3b7a0a.d0bFa7a0a.j0bFa0a.g0b.m0a.r" },
    { 24, 31, 0, 0,
      ".f0b.e0b.n0a3a1a0e1a3a0a.n0a3a0a5aDc5a0b.n0b5aDe0a.p0aDaEa1aDaEa1aDa0a.o0a5aDf0a.o0a5aDa3f0a.n0a3e0b8a3a0a.m0a1a3d0c3a0a.j0c1a0a3g0a.j0a1a9c8a1a3b4b0b"
      "9a0b.f0b1a9a1a9a1a9b8a0a3c0a1a9b0a.d0a1a9b1c9a1a9bEa0c1c3b0a.c0a3cFa0b1a9f1a0c3c0a.b0a3bFa0a.a0b1a9bEc9a0a.a0aFa0aFa0a.b0aFa0b.c0a1a9f0a.b0a.a0a.d0a.d"
      "0a5aDc9cDa0a.n0a5bDg0a.l0a1a9a1a5bDd9a0a.l0a1b9b5bDc9a0a.j0b1b9d0a5aDa1a9b0a.g0c1b9a1a9b0a.a0a1a9c0a.f0a1a3a0a1a9a1a9b0a.b0a1a9c0a.f0aDb1a9a1a9a0b.c0a"
      "9a1a9b0a.f0aDc0c.d0b1a9b0a.g0a5aDa5a1aDa0a.c0a1a0a1c0a.h0a5a3b5a0a.c0a5aDb1a0a.i0a1a7b3a0a.c0aDc5a0a.j0b7a0a.d0a5aDa5a3a0a.j0aFa0a.f0a1a3aFa0a.k0a.h0a"
      "Fa7a0a.h" },
    { 24, 31, 0, 0,
      ".h0b.e0b.n0a3a1a0e1a3a0a.n0a3a0a5aDc5a0b.n0b5aEbDaEb0a.p0aDb1aDb1aDa0a.o0a5aDf0a.o0a5aDa3f0a.n0a3e0b8a3a0a.i0c.a0a1a3d0c3a0a.f0c1a9b0c3g0a.f0a3c0a1a9c"
      "0a1a3b4b0c.e0a3bFa3a0a1b9a1a9b8a0a3c0a9a0a.d0aFa0e1b9cEb0c9a1a9a0a.d0a.e0a1b9f1b9b0a.k0a1a9bEc9a0a1b9b0a.j0a5a9f1a0a1b3b0a.i0a5bDa9d5a0bFa3c0a.g0a1a9a"
      "Dg0a.a0cFa0a.f0a1a9a1a9a5aDd5a0a.d0a.e0b1a9a1a9c5aDb9c0a.h0b1c9c0b5a1a9c0a.g0a1a0a1b9a1a9a0a.b0a1b9b0a.g0a3aDb1b9a0a.d0a1b9b0a.f0aDc0c.e0a1a9a1a9a0a.f"
      "0a5aDa5aDa0a.g0a1a9b0a.g0a5a3b0a.f0b9a1a9a0a.h0aFa7a0a.f0a3aDb0b.g0aFa7a0a.g0aDd0a.h0b.h0a5aDa5a3a0a.s0a5a3aFa7a0a.s0cFa0a.c" },
    { 24, 32, 0, 0,
      ".z.f0b.a0d.q0a3a0a5bDa0c.p0a5aDc3b0a.o0a1aEaDa1aEaDa0a.n0b3a5aDf0a.l0a8a0b3cDd0a.l0d3eDb0a.l0a3j0a.m0a4d3d0a.o0a3c0b3a0b.p0c1a9a1a9a0a.p0a1aEa1b9a1a9a"
      "0a.n0a1aEc1b9b0a.n0a1d0a1b9b0a.m0a1aEc1a0a1b9a0a.m0a1e0a1a9b0a.m0a1e8a0a1a9a0a.n8a5d1b9b0a.m0a3a8a5b1b9a1a9a0a.l0a3a0a8b5a3b1a9a0a.m0aFa0a1a0a3d0b.n0b"
      "1a0aFa8aFa0a9a0a.o0a1a0b1a0a9b0a.o0a1a0a1b9c0a.o0a1a0a1c9a0a.o0b1a0a1b9b0a.l0c5aDa0b1c9a0a.k0a7b3a5aDb0b1a9a1a0a.k0aFa0a3b0b5aDb0b.o0a7b3a5aDb5a3a0a.n"
      "0aFa0a3a5aDa5a3a1a0a.h" },
    { 24, 30, 0, 1,
      ".z.c0b.a0c.r0d3b0a.p0a5bDa3b0a.p0a5a1aEaDb0aDa0a.m0c5bDf0a.k0a8a0a3dDe0a.k0c3fDc0a.k0a3iDb0a.l0a4d3d1a0a.n0a3e0e.n0d1d9a0a.o0a1bEa1b9a1a9a0a.n0a1aEc1b"
      "9a1a0a.n0a1e0a1a9b0a.m0bEc1a0a1b9a0a.m0a3a0a1b0b1a9b0a.m0a3a0c1b9c0a.n0b3c9a1a9a0b.o0a3c1a0d.n0bFa7aFa0a1a0a9a0a.m0a1b0c9a0a1a0b.m0a1a9a1a9a1a9b0a3a1a"
      "0a.m0a1c9a1a9a8aDa5a0a.n0b1c8aDc0a.p0d5b1a0c.p0a3c0a8a3a1a0a.o0a3aFa0bDa3b0a.p0a7aFa0aDb5a0a.o0aFa0b3aDa5a0a.f" },
    { 24, 30, 0, 2,
      ".z.d0b.a0c.q0b3a0a3c0a.o0a5aDb0a3a1a0a.o0aEaDa1aEaDb0aDa0a.l0b5bDg0a.l0a8a0a3cDe0a.l3a0b3fDb0a.l0a3iDa0a.m0a4c3d1a0a.o0a3e0e.n0d1a9a1a9c0b.l0c1aEa1c9d"
      "0b.i0a3cEc1a9a1a9a1a9c0a.h0a3a8aFa1e9a0a8a9a1a9a0a.h0aFa8a0aEc1c0a8a0a9a1a0a.i0c1d0f9a0a.k0a1cDa5a0aBa3c0a.m0aDc5b0aFa8aFa0a.n0aDa5b1b0c.o0b1a9a1a9c0e"
      ".j0a1d9c0a1a9b3a1a0a.h0a1d9c0b9a1aDa5a3a0a.h0a1c9a1a9a0b1b0aDb5a0a.h0a1d9a0a.b0b5aDb0a.j0a1b9b0a.b0a1a3b0a.k0a1c9a0a.c0a3a7aFa0a.h0c5aDb9a0a.d0c.h0a7b"
      "3a5aDb5a3a0a.n0aFa0a3a5aDa5a3a1a0a.j" },
    { 24, 32, 0, 0,
      ".j0a.v0a3a0c.r0d3b0a.p0a5bDa3b0a.p0a5a1aEaDb0aDa0a.m0c5aDg0a.k0a8a0a3dDe0a.k0c3fDc0a.k0a3iDb0a.l0a4d3d1a0a.n0a3f0d.n0e1b9c0a.o0a1aEa1a9a1a9c0a.n0aEc1a"
      "9a1a9b0a.n0a1e0a1a9b0a.m0aEc1b0a1b9a0a.n0a1d0a1a9b0a.n0a1c0a1c9a0a.n0a1a0c1b9a1a0a.o0a3c1a9a1a0a.p0a3c1a0c.o0bFa7aFa0b5a0a.o0a1a0c1a9a0b.o0a1b9a1a9a1a"
      "9a0d.m0a1d9b0b3a1a0a.m0b1c9b0a5a3a0a.o0a1a9a1a9b0b.q0a1a9a1a9a0a1a0a.q0a1a9aDa5a3a0a.p0a7a0aDc1a0a.o0aFb3a5bDa0a.p0aFa0a3b5a0a.d" },
    { 24, 29, 0, 2,
      ".z.g0d.r0b3b0a3a0a.p0a5b3a1a0c.p0aEaDb0a5aDa0b.l0c5bDf0a.k0b3dDf0a.k0b3fDd0a.k0a3hDc0a.l0a4c3e1a0a.n0a3c1a0h.i0aFa0e1c9a1a9c0b.g0a3b1a0a1b9a1a9d1a9c0a"
      ".e0aFa3a1b0a1a9a1a9e0b1a9a0a.f0b1e9a1a9d0a1a9a0a.i0a1e0a1a9b1a0c.k0e1a9b1aDa0b.o0a5a1b5aDb0a.p0a5cDa5aDa0a.q0a5b9bDa0a.p0a1a8a5a1a9b0a.o0a1a9a1a0a1b9b"
      "0c.l0a1c0a1c9b0a1a0a.j0a1c9b1c9a1a0a3a1a0a.i0a1b9a1a9a0b9a1a9aDc0a.h0b1c9b0a.a0b3a5aDa5a0a.g0a3a1a0a9a1a0c.b0a3b5a0a.g0a7a3a5aDc5a3a0a.b0a7aFa0a.h0aFa"
      ".a3a5aDb3a1a.d0b.f" },
    { 24, 31, 0, 0,
      ".z.j0b.a0b.r0d3b0a.p0a5bDa3b0a.p0a5a1aEaDb0aDa0a.m0c5aDf0a.l0a8a0a3cDe0a.i0e3fDc0a.h0a3b9a0a3a0c3d5a0a.h0a3c1a9a0c4b3b1a0d.f0aFa8aFa0d3c1a0a8a1a9c0b.e"
      "0c.d0d1b9a1a9a1a9b0a.k0a1aEc1b9a1c9b0a.j0a1h0a1b9a0a.j0a1aEc1b9a1a.a0a9a1a9a0a.i0a1g0a.a8a1a9b0a.h0a5bDb1c0c1c9a0a.g0a1a5aDa5aDd5a0a3b9a1a0a.h0a1a5bDe"
      "5a0aFa8a3b0a.g0a1b9a5bDb5a1a9b0b8aFa0a.g0a1c9a5a0a1b9a1a9a0a.a0b.h0a1b9b0b1c9c0a.j0a1c9a0a.a0a1c9b0a.k0a1c0b.a0a1a9a1a9a0c.i0a1b9a0a1a0a.a0a1a9a1a0a3a"
      "1a0a.i0bDb3a0a.a0a1d5b0a.h0a3a5aDb5a0a.b0b1aDc0a.h0aFa3a5aDa0a.c0a3a5aDb5a0a.h0a7aFa0b.d0a7a3b5a0a.j0b.g0aFa0b.u0a.e" },
    { 24, 31, 0, 0,
      ".i0b.e0b.n0a3a1a0e1a3a0a.m0b5bDb5a0a3a0a.o0a5aDd5a0b.n0a5a1aEaDa1aEaDa0a.o0a5aDf0a.n0a3fDb0a.m0a3a8a0b3e0a.m0a3a0c3d1a0a.n0a3g0a1a0c.i0b9a0b4b3b1a8a9d"
      "0a.g0a1a9a1a0a3c0a8a1a9a1a9a1a9b0b.d0a3b1c0cEa1a9a1c9a1a9c0a.b0a3c0c1f9a1a0bFa3c0a.b0aFa0aFa0a.a0a1aEc1c0b.a0aFa3b0a.c0a.a0a.b0a1g0a.c0bFa0a.h0a5a1cDc"
      "5a0a.d0a.h0a5bDf5a0a.m0a1a5aDe1a9b0a.l0a1a5bDb5a1a9a1a9a0a.k0a1b9a5b0a1c9c0b.i0a1c9a0a.a0a1c9c0c.g0a1b9a1a0a.b0a1a9a1a9a1a0a3a1a0a.f0a1c9a0a.c0b1b9a1a"
      "Db0a.g0a1a9a1a0b.d0cDc0a.g0a1c0a1a0a.c0aDa1a5aDa5a0a.h0a1aDb5a0a.c0a5a3b5a0a.i0a5aDc0a.c0a3a7b1a0a.i0a3a5aDa5a0a.d0a7a0b.j0aFa3a1a0a.f0aFa0a.j0a7aFa0a"
      ".h0a.c" },
    { 24, 31, 0, 0,
      ".g0b.e0b.n0a3a1a0e1a3a0a.m0b5aDc5a0a3a0a.o0aEbDaEbDa0b.n0a5a1aDb1aDb0a.o0a5aDf0a.n0a3fDb0a.m0a3a8a0b3e0a.m0a3a0c3d1a0a.a0c.j0a3g0c9c0c.g0c4b3b1a0a9d0a"
      "3c0a.e0a9a0a3c0a8a1a9a1a9a1a9a0a3aFa3b0a.c0a9c0cEb9a1a9a1b0eFa0a.c0a1a9a1g9a1b0a.e0a.c0a1a9a1b0a1aEc1c0a.i0a3b1b0a1h0a.h0a3cFa0b5a1fDa0a.h0aFa0c.a0a5b"
      "Df9a0a.h0a.d0a1a5bDb5aDa1a9b0a.k0a1c9a5c1a9a1a9b0b.i0a1b9a1b0b1b9a1a9b0b.h0a1a9a1a9a0a.b0a1b9a1b0a1a0a.f0a1c9a0a.d0a1c5aDa3a0a.f0a1b9b0a.e0cDc0a.f0a1c"
      "0a.g0aDa5aDa5a0a.f0a1b9a0b.f0a3b5a0a.g0bDb3a0a.f0a7aFa0a.h0aDd0a.g0a7aFa0a.g0a3a5aDa5a0a.h0b.g0a7aFa3a5a0a.r0aFa0c.p" },
    { 24, 30, 0, 2,
      ".z.h0e.p0c5a0b8aDa0a.a0a.l0a3a0a5aEa0cEaDa0a3a0a.k0a1a0aDb3cDb0a3a0a.l0a5aDa3a4c3aDb0a.m0a5a3gDa0a.n0a3g0a.o0a1a3f0a.o0b1a3d0b.n0a1a9b1d9b0a.l0a1a9j0a"
      ".j0a1a9b1a9bEa9b1a9b0a.j0a1a9a8a1a9aEc9a8a1a9b0a.h0a1a9b8a1a9e8a1a9b0a.h0a1b9a0a1a9aEc9a0a1a9b0a.h0a1a9a8a0a1a9e0a1a9b0a.h0a1b0a8a5aDe0a1b9a0a.h0a1a8a"
      "3b0aDf3c0a.h0a1a3c0a5aDd9aFa3aFa0a.i0aFa3aFa0a1a5a0aDa9b0c.k0b1b9b0a1a9b0a.n0a1a9a1a9a0a1b9a0a.n0a1b9b0a1a9b0a.n0a1a9a1a9a0a1b9a0a.n0a1b9b0a1a9b0a.n0a"
      "1a9a1a9a0a1b9a0a.k0c1aDb5a3a8a5aDa3b0a.i0a7bFa5aDc3a8a5a3a7b3a0a.h0aFa0a1a3a5aDa5a1a8a1a3a1aFa3a0a.e" },
    { 24, 32, 0, 0,
      ".g0b.a0e.a0b.m0a3a0a5bDc0a3b0a.k0a3b5bDe3b0a.k0a3a5aEa1aEaDaEa1aEaDa0a.m0a5aDh0a.m0a5bDa3cDc0a.m0a5a3gDa0a.n0a3b0b8a3c0a.n0a3b0c3c0a.n0a3g0a.p0a3a4c3a"
      "0b.o0a8a0a3c0a1a0a.n0a1a9b0c1a9b0a.l0a1a9j0a.j0a1a9b1a9bEa9b1a9b0a.j0a1a9a8a1a9aEc9a8a1a9b0a.h0a1a9b8a1a9e8a1a9b0a.h0a1b9a0a1a9aEc9a0a1a9b0a.h0a1a9a8a"
      "0a1a9e0a1a9b0a.h0a1b0a8a5aDe0a1b9a0a.h0a1a8a3b0aDf3c0a.h0a1a3c0a5aDd9aFa3aFa0a.i0aFa3aFa0a1a5a0aDa9b0c.k0b1b9b0a1a9b0a.n0a1a9a1a9a0a1b9a0a.n0a1b9b0a1a"
      "9b0a.n0a1a9a1a9a0a1b9a0a.n0a1b9b0a1a9b0a.n0a1a9a1a9a0a1b9a0a.k0c1aDb5a3a8a5aDa3b0a.i0a7bFa5aDc3a8a5a3a7b3a0a.h0aFa0a1a3a5aDa5a1a8a1a3a1aFa3a0a.e" },
    { 24, 32, 0, 0,
      ".h0g8a0a.n0b1a3aFa5c0a3a0a.m0a1a3cFaDc3a0a.l0a9c1aEaDaEa1aEaDa0a.k0a1a9cDg0a.j0a1a9b1a5a3eDb0a.j0a9b1a3c0b8a3c0a.i0a1b9a0b3b0c3c0a.i0a1a9b0b3g0a.j0a1b"
      "9a0b3b8c3b0a.k0a1b9a0b3e0b.k0a1a9b0a8a0e1a0a.l0a1a9c1e9b0a.l0a1a9dEa9e0a.k0a1a9cEc9d0a.k0a1b9i0a.l0a1a9bEc9b1a9b0a.k0a1a9g0a9b0a.k0a1a9g0a9b0a.k0a8a5a"
      "9eDa0a9b0a.k0a5bDf0a1a9a0a.k0a5cDe0a3b0a.k0a1a5c0aDb9a0aFa3a0a.k0a1a9a1a9a0a1b9a0c.l0a1b9b0a1a9b0a.n0a1a9a1a9a0a1b9a0a.n0a1b9b0a1a9b0a.n0a1a9a1a9a0a1b"
      "9a0a.n0a1b9b0a1a9b0a.m0a3b5bDa8a5aDa3c0a.j0a3a7b3b5a8a5a3b7b3a0a.i0a3aFa1a3b1a8a1a3b1aFa3a0a.d" },
    { 24, 20, 0, 12,
      ".f0b.a0e.a0c.k0a1a3a0a5aDd0a3b0a.k0b3a5aDf3a0a.m0a5aEa1aEaDaEa1aEaDa0a.l0cDh0a.k0a3bFa0aDa3cDc0a.i0b8a3c0a3fDa0b.g0a1a0a3c7a0a3a0b8a3c0a9a0c.d0a1b9a0c"
      "3b0c3b0b1a9a0a3a0a.c0a1d0b3g0b1a0aFa3b0a.c0c8b1a0a3a4c3a8a1b0b3c0a.e0b8c0e1a8c0a7a3a0a.e0a1b5bDa8b5a8a5b1b9a0c.e0a1b9a1a9a5b8b5a1a9a1a9a1a9a0a.e0a1b9c"
      "1a0d1e9c0a.d0a1a9a1a9a1b0a.c0c1a9a1a9c0a.c0a1b9a1a9a0a.f0a1e0b.c0b3a5aDb5a0a.f0b5aDa3b0a.b0a1a7aFa3a5aDa3a0a.f0a8aDa3a7b3a0a.a0a1aFa1a3a5aDa1a0a.f0a8a"
      "5a3a0aFa1a0a.a" },
    { 24, 28, 0, 4,
      ".i0b.e0b.n0a3b0e1a3a0a.m0b5bDc0a3a0a.o0a5aDf0a.n0a5aEa1aDaEa1aDa0a.o0a5aDf0a.n0a3eDc0a.m0a3a8a0b3dDa0a.m0a3a0c3e0a.j0e3h0a.i0a3d0a4d3a0a3a8a9a0a.g0a3b"
      "0a3a0a1a0a3c0a8a1a9c0a.f0aFa0bFa0b1a0c1a9a1a9a1a9a0a.g0a.b0a.b0a1aEc1c9a1a9a0b.l0a1e0a1a3d0a.l0bDd0a3a0a3c0a.j0a5aDe0aFa0bFa0aFa0a.h0a1b5aDc1a9b0a.a0a"
      ".a0a.h0a1d0a5a1a9a1a9a0a.l0a1c0b1c9b0a.l0a1d0a1b9a1a9b0a.l0b1b9a0a1b9c0a.m0a1b0b1c9b0a.k0b1a5aDb5a0a1a9a1a9a0a.j0a7aFa3a5aDb1a0a1b9b1a0a.i0aFa0a.e0a1a"
      "Dd0a.j0a.f0a5a3b5aDa0a.r0a7aFa3a1a0a.c" },
    { 32, 24, 0, 1,
      ".j0b.a0e.a0b.t0a1a3a0a5aDd0a3b0a.s0a3a5aEa5bDb5aEaDa0b.t0aEa0a1a5aDa5a0a1aEaDa0a.t0aEa0bEaDaEa0bEaDa0a.t0a5aEbDcEb1a0a.d0a.j0a.a0a.c0a5bDa3cDc0a.a0aFa"
      "0aFa0b.g0aFa0aFa0a.c0aDa3a0b8a3bDa0a.a0a3dFa0a.f0a3c0b.b0a3b0c3b0a.a0a9a3d0a.f0aFa3c9b0c1a3f0b9b1a3cFa0a.f0a3b1b9b1a0b3a0c3a0b9a1b9a1a0c.h0c1b9c1a0a3a"
      "0a3a0a9a1d0b.o0a1a8a1c0c1d0b.e0b.l0a8a1a8aEc1a0c.f0a7aFa0a.d0b.d0c8a0a5b0aDa9c0b.c0a3a7a0a.d0a7aFa0a.b0a9d8a0aDb1a9a1a9c0a.a0a5a3b0a.e0a7a3a0b9c1a9a1a"
      "9a5aDa9a1a9a1a9a1a9a0aDb8a3a0a.e0a3b5b0a9a1a9a1a9a5d1a0a1b9a5aDb8a5a0a.f0a8a5a8aDb5a9a1a0a8d0d1b5aDa8a5a8a0a.g0a8a5a8aDb1a0a.a0d.d0b3a5b8a1a0a.g0a1a8a"
      "5a8a5a3a0a.k0a1a3a5a0a.i0a5a8a5a3a1a0a.l0c.k0a1a8a3a0a.z.b0c.v" },
    { 24, 25, 0, 7,
      ".d0b.a0e.a0b.l0a1a3a0a5bDc0a3b0a.k0a3a5aEa5aDc5aEa3a0a.l0a5aEa0a1a5aDa5a0a1aEa0a.m0aEa0bEaDaEa0bEa0a.m0a5aEbDcEbDa0a.m0a5bDa3cDc0a.n0aDa3a0b8a3bDa0a.n"
      "0a3b0c3b0a.n0b1a3f0a.m0a1b0a3a0c3a0a1a0a.l0a1b8a0a3a0a3a0b1b0a.k0a1b9a1a0c1b9a1a0a.k0a1a9a0b8b0b9a1a0a.l0a1b9a1f9a0a.m0a1aFa0aFa3bFa9a0a.o0a3c8a3b0b.n"
      "0a1a0f9a0a.n0a1d0a1b9a0a.m0a1b9c0a1a9b0a.l0a1b9a1a9a1a0a1b9b0a.k0a1c9a1a9a0a1a9a1a9a1a0a.i0a5aDa1c0d1c9a1a0a.h0aDb3a0b1a0a.a0c1aDb0a.i0a5a3aFa7a0a.b0a"
      "7aFa3a5a0a.h" },
    { 32, 30, -8, 2,
      ".z.w0b.a0b.z0d3b0a.x0a5bDa3b0a.x0a5a1aEaDb0aDa0a.k0a.i0c5aDg0a.i0a.a0a.g0a8a0a3dDe0a.j0a.d0b.b0c3fDc0a.i0fBb0a.a0a3iDb0a.h0a9aBa9aBa9a3bBb0a.a0a4d3d1a"
      "0a.j0a9a3c0e.b0a3f0e.h0a3a0cFa3c1f9a1a9g0b.f0b.c0aFa3b0a8c1a8a1c9a1a9f0a.k0a9bBa0f8a1b9a1a9b1a9c0a.k0c.f0a1a8a1a9c1a0a1a9a0a.u0a1a9a1a9c0c.v0a1b9d0a.x"
      "0a1c9aDb0a.x0aDf0a.x0a5bDe0a.v0a8a1b5bDc0a.u0a8a1b9a1a9a5aDa0b.u0a8a1a9a1a9b0a1a0a9a0b.s0a1c9a0b1b9d0b.q0a8a1a9a1a0b8a1b9a1a9a3a1a0a.p0a1c9a0a.a0b1b9a"
      "1aDa3a0a.o0c1c0a.c0a1bDb5a0a.n0a3a5aDc5a0a.b0a7aFa5aDb0a.n0a7aFa3a5aDc3a0a.a0aFa0a3a1a0a.o0aFa.a1a5aDa5a3a1a0a.b0a.a0b.c" },
    { 32, 31, -8, 0,
      ".z.x0b.a0c.y0c1a3b0a.x0a5aDb3b0b.j0a.l0a5a1aEaDb0aDa0a.i0a.a0a.i0c5aDg0a.i0a.d0b.c0a8a0a3dDe0a.h0fBb0a.b0c3gDb0a.g0a9aBa9aBa9a3bBb0a.a0a1a3iDa0a.h0a9a"
      "3c0h4d3e0a.i0a3a0cFa3c1a9b0a1a3d0a8a1a9b0d.e0b.c0aFa3b0a1c0e9a1a9g0b.i0a9bBa0e1aEc1b9a1a9a1a9a1a9b0a.i0c.d0a1e9a1a9a1a0a1a3b9b0a.p0a1aEc1a9a1a0cFa8a3b"
      "0a.p0a1h0a.a0b8aFa0a.p0a5a1dDc0a.c0b.q0a5cDe0a.u0a1a8a5cDa5aDa1a0a.u0a1c5c1b9a0a.t0a1c9a1a0a1b9a1a9a0a.s0a1b9a1a0c1b9b0a.s0a1c9a1b0a1c9a1a0a.s0a1c9a3a"
      "1a0a1a9a1a9a1a0a.s0bDb5a3a0a1b9a1a0a1a0a.r0a3a5aDb1a0b1c5a3a0a.r0aFa3a5a1a0a.b0bDc0a.r0a7aFa0b.b0a3a5aDb1a0a.s0b.d0a7a3a5a1a0a.z.a0aFa0b.z.c0a.f" },
    { 32, 29, 0, 2,
      ".k0b.a0e.a0b.t0a1a3a0a5bDc0a3a1a0a.s0a3b5bDe3b0a.s0a5bEb5aDa5aEbDa0b.t0a5aEa1aEaDaEa1aEaDa0a.u0a5bDf0a.v0a5a3g0a.w0a3b0b8a3b0g.q0a3b0c3b0a9c1a3b0a.p0a"
      "3f0a9b1b0a3c0a.p0a3a4c3a0a9a1b0a.a0aFa0aFa0a.m0a1a0a3d0a9a1a0b.c0a.a0a.m0a1b9a0dEa1a0a.u0a1a9g1a0a.u0a1a9b1a9aEc0b.u0a1a9b1aDe0b.t0a1b9a0a5aDc0a9b0a.t"
      "0a1a9a0a5bDa1a9c0a.t0a8a1b0a5a1c9c0a.s0cBb0b1c9b0a.r0a1b0aBb8a0c1c9a0a.p0a1b0a3aBa9a3a0a.a0a1c9a3a0a.o0a1b0a3aBb3a0a.b0a1cDa0a.o0a1b0a3aBa9a0a.c0a5d0a"
      ".n0a5aDa1b3bBa.d0a5a3a5a0a.o0a1a5aDa0a3a0a3a0a.c0a3a7a3a0a.p0a1aFa3a0a9a0a.e0aFa0a.q0aFa7a0a.a0a.g0a.s0b.t" },
    { 24, 40, 0, -8,
      ".i0aFa0a.t0a3aBa9a0a.s0a3aBb0a.s0a3aBa9a0a.s0a3aBb0a.r0a3c7a0a.r0a3aBb7a.s0a3aBbFa0a.r0b3b0f.a0b.k0a1a7a3a0aDa0b8aDa0b3a0a.j0a1a9b0aEa0cEaDa0a3a0a.j0a"
      "1b9a0a5a3cDb0aDa0a.j0a1a9b0a3a0c3aDb0a.k0a1b9a0b3c0a3aDa0a.k0a1a9b0a3f0a.l0a1b9a0a3f0a.l0a1a9b0a3e0a.m0a1b9a0a1a3c1a0a.m0a1c9a8e0a.n0a1a9a1a9bEa9c0c.k"
      "0a1b9a1aEc1a9d0a.j0a1c9e1a9a1a9b0a.j0a1a9a1aEc1a9a1a9a1a9a0a.j0a5a9g0b1b9a0a.i0a5aDe5b0aFa3c0a.h0a1a5cDd0a.a0b3b0a.h0a1a9a1a5bDb9b0bFa3a0a.h0a1a9a1a9b"
      "5b9a1a9b0c.i0a1b9c0a1b9a1a9a0a.k0a1a9a1a9a0a.a0a1b9b0a.j0a1a9a1a9b0a.b0a1b9a0a.j0a1b9b0a.c0a1a3a1a0a.j0a1a9a1a9a0a.c0a5aDb1a0a.i0a1b5a1a0a.c0a5aDa5aDa"
      "0a.i0a1a5aDb0a.d0a1a5a3b0a.h0aDc5a0a.e0a1a3aFa7a0a.g0a3b5a1a0a.f0d.g0a7aFa3a1a0a.r0aFa0c.t0a.q" },
    { 24, 40, 0, -8,
      ".j0aFa0a.t0a3aBa9a0a.s0a3aBb0a.s0a3aBa9a0a.s0a3aBb0a.s0b3a7a0a.r0aFa3bFa3a0a.q0a3bBb3b0a.o0a3cBb3c0a.n0a3c0b3b9a0a.m0a1b9a0d1a9b0a.l0a1a9b0b8a3a0a9b0a"
      ".k0a8a1a9a0dEa0a1a9a0a.k0a1a9b0a3d0a1b9a0a.j0a1b9a0d3a0a1a9b0a.j0a1a9b0a3c0b1b9a0a.j0a1b9a0a3d0a1a9b0a.j0a1a9a1a0a3d8a1b9a0a.j0a1b9a1b3b1a0a1a9b0a.j0a"
      "8a1b9a8a0b8a1a9a1a9a0a.k0a1a9a1a9bEa9d0a.l0a1b9a1aEc9b1a0a.l0a8a1b9f1a0a.m0a1cEc9a1b0a.m0a1b9a1a9c1a0a.n0a1c9d1a0a.n0a5bDe5a0a.n0a5bDf0a.n0a8a5bDd9a0a"
      ".n0a1b5cDa9a1a9a0a.m0a8a1b5a0a1b9b0a.l0a8a1b9a1a.a0a1b9b0a.k0a1b9a1a0a.a0a1a9a1a9a0a.j0a8a1d0a.a0a1b9b0a.j0a1c9a1a0a.a0a8a1b9a0a.j0a8a1a9a1b0a.b0a1a9a"
      "1a9a0a.i0a1d0a.c0a8a1a9b0a.h0a1a5aDb1a0a.c0a1aDc3a0a.f0a7b3aDb5a0a.c0a5aDa5a0a7b0a.e0aFa0a1a5b1a0a.c0a1a5a1a0a1aFa0a.b" },
    { 32, 30, 0, 2,
      ".z.p0b.a0b.z0a3b0d.z0a3bDc0a.x0a5a0aDbEa1aDa0a.v0a5bDf0c.i0a.j0a5cDb3d0a8a0a.g0a.a0a.i0a5c3f0c.b0b.d0a.j0a5b3i0a.a0aBb0f.j0a1a3d4d0a.a0aBb3b9aBa9aBa9a"
      "0a.g0e3f0h3c9a0a.f0b1d9j1a3cFa0c3a0a.e0a8a1d9b1a9a1g0a3bFa0a.c0b.d0a8a1i8a0fBa9b0a.j0a8a1a0a1e8a9a0a.f0c.l0c1d9b0a.x0a1c9a1a9a0a.x0a5b1b9b0a.w0a5cDd0a"
      ".w0a5dDc0a.w0a5e9c0a.v0b5b1a9a1a9c0a.s0b1a0a1a0a1b9a1a9b0a.q0b9a1a9a1a9a1a0b1a9c0a.p0a1a3a1a9a1d0b1b9b0a.p0a3aDa1d0b.a0a1a9c0a.p0a5aDb1b0a.c0a1b9a0c.p"
      "0aDb5aFa7a0a.b0a1aDc5a3a0a.p0a1a3a0aFa0a.a0a3aDc5a3aFa7a0a.p0b.a0a.b0a1a3a5aDa5a1a.aFa0a.m" },
    { 32, 31, 0, 0,
      ".z.o0c.a0b.z0a3b0d.z0a3bDc0a.x0a5a0aDbEa1aDa0a.v0a5bDf0c.i0a.j0a5cDb3d0a8a0a.g0a.a0a.i0a5c3f0c.b0b.d0a.j0a5b3i0a.a0aBb0f.j0a1a3d4d0a.a0aBb3b9aBa9aBa9a"
      "0a.g0e3f0h3c9a0a.f0b1d9j1a3cFa0c3a0a.e0a8a1d9b1a9a1g0a3bFa0a.c0b.d0a8a1d9a1d8a0fBa9b0a.j0a8a1a0a1e8a9a0b.e0c.l0d1d0c.x0a1d9b0a.x0a5c1aDb0a.x0a5bDd9a0a"
      ".v0a1b5aDc1a9b0a.t0a1c9aDa0a1b9c0a.s0a1b9b0a.a0a1b9b0a.r0a1b9c0b1b9c0a.p0b1c9b0b1e0a.p0a1a3a1b9b1a0bDb1a0b.q0a3aDa1d0a.a0aDa5a3a0a.r0a5aDa5a1b0a.b0a1a"
      "3b0a.r0a1aDb3a0a.d0b7a0a.s0a1a0aFa0a.d0aFa0a.u0aFa7a0a.e0a.w0b.z" },
    { 24, 31, 0, 0,
      ".q0b.n0d.d0a3a0a.l0a3b0c.c0a3a0a.l0a1a3a5aDb0a.b0a3a0a.k0a5a0a5aDaEa1aDa0a.a0b.l0a5aDf0c.l0a5aDd3d0a8a0a.k0a5aDb3f0c.k0a5aDa3i0a.k0a1a3f4c0b.k0e3e0b3a"
      "0a.j0a8a1b9a1a9a0c3c0a.j0a1b9a1a9c0a9a0a3b0a.i0a8a1c9a1a9a1a9c1a8a0a.i0a1k0b.j0a1e8b0d.l0a1d9b0a.p0a5cDc0a.q0a5aDd0a.q0a5cDa9b0a.q0a5b9a1a9b0a.o0a8a0a"
      "1b9a1a9b0a.n0b1a0c9c0a.n0a1a0a1a0a1b9b0a.n0a3a0b1b9b0a.p0b1b9a1a0a.q0a3aDa1b0a.r0a1a5aDb1a0a.r0a5bDa3b0a.r0b1aFb0a.u0aFa0a.i" },
    { 24, 27, 0, 0,
      ".p0c.m0d.c0a3c0a.k0a3b0c.c0a3c0a.j0a1a3a5aDb0a.b0a3c0a.i0a5a0a5aDaEa1aDa0a.a0a3c0a.i0a5aDf0b1a9b0a.i0a5aDd3d0a9c0a.i0a5aDb3f9c1a0a.i0a5aDa3c4b1a9b1a9a"
      "0a.j0a1a3e9c1a9a0a.l0e9a1a9a1a9a0a.n0a8a1a9a1a9a1b0a.o0a1c9a1b0a.o0a8a1e0a.p0a1c0d.p0a1dDa0d.n0a1bDc1b9b0a.m0a5aDc9a1a9a1a9b0a.l0a5aDa5aDa1c9a1a9a0a.l"
      "0a5d0b1b9b0a.m0a5a0c1a9a1a9a0a.o0b1b9a1a9a0a.p0a3aDa1b9a0a.q0a1aDb5a1a0b.q0a5aDb3b0a.r0b1aFb0a.t0bFa0a.h" },
    { 24, 31, 0, 0,
      ".z.g0d.s0a3b0c.r0a1a3a5aDb0a.b0b.l0a5a0a5aDaEa1aDa0a.a3b0a.k0a5aDf0e.j0a5aDd3d0a8a0b.j0a5aDb3f0d.j0a5aDa3i0b.j0a1a3f4c0b.l0d3d0b3b0a.k0a1a9c1a0a9c3b0a"
      ".k0a1a9a1a9a1a9a1a9c0a.l0a1b9a1a9a1a9a1a0b.l0a8a1b8b1a8a0b.n0a8a1c0d.o0d5aDb0b.o0a5cDc9a0a.p0a5cDa1a9b0a.o0a5c1c9a0a.p0a5a8b0a1b9a0a.p0c8a1a9b0a.r0a1a"
      "9a1a9a0a.q0a8a1b9b0a.q0a8a1a9c0a.q0a1aDa1a9b0a.p0a3aDc8a0a.q0a1a5aDc1a0a.q0b5aDa3c0a.r0b1aFb0a.t0bFa0a.f" },
    { 24, 27, 0, 0,
      ".z.i0d.s0a3b0c.r0a1a3a5aDb0a.p0a5a0a5aDaEa1aDa0a.o0a5aDf0c.l0a5aDd3d0a8a0a.k0a5aDb3f0c.k0a5aDa3i0a.k0a1a3e4d0b.l0e3c0b9a0a.k0a8a1b9g0a.l0a8a9a1a9a1a9f"
      "0a.k0a8a1a9a1a9a1a9a1d0a.k0a8a1a8e0d.m0a8a0a1b0b9a.p0a5aDd9d0a.m0a5bDc1a9a1a9b0b.l0b5b0a8a1a9a1a9a1a9a0a.l0c8a1d0a1a9a0a.n0a8a1b0b1b9a0a.m0a1a3a5a1d9a"
      "0a.n0a3aDc5a0a1a0a3a0a.m0a1a5aDc3a0bFa0a.n0a5aDa5a3aFa0a.a0a.p0b1a3aFa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".i0d.r0b5bDb.q0a3b5aDc.q0a3a5aEa1aDa1a.r0a5aDd.r0a5a3d.s0a3d.r0a3a0b8a3a.r0f.r0aFa3a0b3a0a.d0b.k0a3d9b0d3a7a0a.j0a7a3b1b9a1a9d0b.k0d1b9a1a9a1a9b0a.j0a"
      "1d0b1c9a1a9a0a.k0a1a8a0f1c0a.l0a1a8b.d0c.l0a1a9c0a.c0c.l0a1a9a1a9b0c1a9b0a.k0a1b9a1a9a1a0a1a9a1a9b0a.k0c8a1a0a1a9a1a9c0a.k0a3a5a1e9a1a9a0a.l0a3aDb1c9a"
      "0a3a5aDa0a.k0a5bDb3a9a0a3c5a0a.l0a5b3aFa0b3aFa3b0a.m0a3bFa0a.a0aFb0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.a0b.q3bDb0a3b0a.p0a5aDb5a3b0a.p1a3b5aDa5a0b.p0a3b0a5aDb0a.p5a0c5aDb0a.p5dDc0a.p3a5aDe0a.j0a.e1a3a5aDd0a.i0a3a0a.d0c1a5aDa0a.j0a3a0k.l0a1a9a1a9a1a"
      "9a1a9b8a0a.k0a1e9a1a9a1a9b0a.k0a1h9c0a.l0d8a0c1a9b0a.o8a0a5bDa5aDa0a.m0a1a9a1a5bDd0a.l0a1a9a1a9a1aDa5aDa5aDa0a.l0a1b9a1c5c0a.l0a1d0f.m0a1b0b1a0c.o0a1a"
      "0a1c5a3a1a0a.m0a3a0b1bDd0a.m0a3a0b1a5aDc5a0a.n0bFa3b5c0a.p0aFa0a3a1a0b.r0a.a0b.p" },
    { 24, 27, 0, 0,
      ".o0b.u0a3a1a0c.q0a3c5aDa5a0b.n0a5a0a3a5aDb0a3b0a.m0a5cDc5a3b0a.m0a5bDe5a0a.m0a1a3b5aDe0a.m0a1a3dDc0a.k0b.a0b1a3dDb0a.j0a3b0a1b0b1a3b0b.k0a3a8a1b9a1b0c"
      "9a1a0a.j0a1c9a1a9g0a.k0a1a9a1a9h0a.j0a3a1b9a1a9f1a0a.k0a7a0a1a9a1a9d0a8a0a.l0a5a0a1b9c1a0b.l0a8a5cDd9b0b.k0a8a5bDa5aDa5a9a1a9a1a9a0a.j0a8a5f1c9b0a.k0b"
      "8a5a.d1c9a0a.l0c.e0a1a0a.l0a8a1b.e1a0a9a0a.j0a5a3a1b.e1bDa0a.i0a5aDa3a1a0a.f3aDa0a.j0a3bDa0a.f3a0a.l0a1a0a7a.f0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.g0b.m0a3a0a.d0c1a0a.l0a3a0a.c0c1a3a0a.l0a3a0a.b0a5bDb3a0b.l0b.a0a5a1aEa5aDa0aDa0a.m0b5gDb0a.k0a8a0a3e5bDb0a.k0c3g5aDa0a.k0a1a3iDa0a.k0b4d3f0a.j0a"
      "3a0a1a3d0e.k0a3c0d9d0a.k0a3b1a9a1a9a1a9e0a.j0a3a1c9a1a9a1a9a1a9b0a.k0c1f9a1a9b0a.m0c8b1b9c0a.o0c1c9b0a.p0a1c9c0a.p0a5cDc0a.o0b5bDd0a.n0a1a9a1a5bDb0a.n"
      "0a1a9a1a9a1a5c0a.n0a1b9c0a5a0a.o0a1c9a1b0a1a0a.o0a1a9a1a9a1a0a1a0a.p0a1d0a3a0a.p0b1aDa3a1a0a.p0a1aDd3a0a.p0a3bDa5b0a.p0aFb3a1a0b.q0aFa0c.l" },
    { 24, 28, 8, 0,
      ".d0c.e0b.m0a3c0a.b0c1a0a.l0a3b0a.b0c1a3a0a.l0a3b0a.a0a5bDb3a0b.k0a3a9a1a0a5a1aEa5aDa0aDa0a.l1b9a8a5fDb0a.j0a3a1a9a1a3d5bDb0a.j0a3a1b9a1a3e5aDa0a.k0b1a"
      "9a1a4b3dDa0a.m0a1a9a1a9a3e0a.m0a1d9a1a0c.o0a1b9e0a.p0a1b9a1a9c0a.p0a1b9a1a9b0a.p0a8a1b9a1a9b.q0b9a1a9c0a.m0e1c9b0a.l0a1b9a1a9a5aDd0a.l0a1a9a1a9bDa5aDc"
      "0a.l0a1b9c1a5bDa5a0a.l0a1c9a1a0a5cDa0a.m0a1a9a1a9a1a0b5a0a.o0a1e3a0a.q0a1bDb3a0a.p0a1aDd5a0a.p0a3b5aDa5a0a.p0aFb3a1a0b.q0aFa0c.l" },
    { 24, 31, 8, 0,
      ".l0b.t0c1a0a.r0c1a3a0a.q0a5bDb3a0b.l0b.a0a5a1aEa5aDa0aDa0a.k0a3b0b5fDb0a.j0a3b0a3e5bDb0a.j0a3b0a3g5aDa0a.j0a1a9a0a3hDa0a.j0a1b9a4c3f0a.j0a3a1b3c0f.k0a"
      "3a1a9a1a0b9e0a.l0a1b9a1a9a1a9e0a.l0a1b9a1a9a1a9d0a.m0a1f9c0a.p0c8a1a9b0a.o0b5cDc0a.o0a1a5bDd0a.n0a1a9a1a5bDb0a.n0a1a9a1a9a5cDa0a.n0a1b9c5a0b.n0a1b9a1a"
      "9a1a0a.p0a1c9a1a0a.r0a1a9a1a9a0a.r0a1b9b0a.r0a1c3a0a.r0a8a1aDb3a0a.p0a1aDd3a0a.o0aFa3bDb5a0a.o0aFa0a1a3a5a0b.q0a.a0c.o" },
    { 24, 37, 8, -7,
      ".z.m0aFa0a.t0a3aBa9a0a.s0a3aBb0a.s0a3aBa9a0a.s0a3aBb0a.r0a3cBa0a.r0dBa0a.p0c1a3b0b.k0e5cDc0a.k0a8a0a1a3a5bDf0a.j0b3c5a1aDc0aDb0a.j0a3d5aEaDa5a0a3bDa0a"
      ".j0a1a3d5c0a3b0b.k0b3c5d0bDa0a.k0a4a0b3b5bDc0a.i0b.b0a3e5bDb0a.h0a3b0b.a0d3b5b0a.i0a3b9b0b9c0d.k0a1b9a1a9a1a9e0a.k0a1a9a1a9a1a9f0a.l0a1e9d0a.n0c1c9b1a"
      "0a.o0a5a0b1a9a0b.o0a1aDa5aDc0a.o0a1a9a5aDd.p0a1b9a5aDb0a.o0a1b9b5b0a.p0a1a9a1a0c.q0a1b9a1a9a0a.r0a1b9a1b0a.r0a1b9a1b0a.r0a1b5aDa3a0a.p0a1a5aDc3a0a.p0a"
      "3bDb5a0a.p0aFa1a3a5a0b.p0aFa0d.o" },
    { 24, 37, 0, -7,
      ".z.z.b0aFa0a.t0a9aBb0a.s0a3aBb0a.s0a9aBb0a.s0a3aBb0a.d0a.n0a9aBb0e3a.m0a3aBb3aFa0a5aDb3a.m0a3aBa3bBa0aDc0a.n0aBa3bBa5aDd.o0a3b0a5aEa1aDaEa0a.n0a1a9a0a"
      "5aDd0a.n0a1b9a0aDa3d0a.m0a1a9b0a3d0a8a.m0a1b9a0a4a0a3b0b.b0a.k0a9a1a0a1a4a0c.b0a3a0a.j0a1a9a0a1bEa9a.c0aFa0a.j0a1a9a1a9aEc.c0a3a0a.j0a1b9a1a9c.d0a.k0a"
      "8a1b9aEc.q0a1a9a1a9b0a.q0a8a1a0b5aDa.r0a5bDc0a.q0a5dDa9a0a.p0a8a5bDa1a9b0a.p0a8a5a1c9a0a.q0b8a1a9a1a9a0a.r0a1b9b0a.r0a1c9a0a.r0a1b9a1a0a.q0b8a1b0a.q0a"
      "1a3a5a1b0a.q0a3aDc8a0a.r0a5aDb3a1a0a.r0a5b3a7aFa0a.r0dFa0a.d" },
    { 24, 32, 0, 3,
      ".e0b.a0d.a0b.m0a1a3a0a5aDc0a1a3a0a.c0a.h0a3b5bDd3c.b0a3a0a.g0a3a1aDg3a0a.b0aFa0a.h0a5aDa1aEaDa1aEaDa0a.c0a3a0a.h0a5aDg0a.d0a.i0a5aDa3f0a.n0a5a3h0a.m0a"
      "1a3a4a3c0b3a0a.n0a1a4b3b0b3a0a.n0b1a4a0a3c0b.n0a1c9a0c9a1a.m0a1b9a1b9aEc9a.m0a1a9a1b9a1a9d.m0a1c0a1a9bEc0a.l0a1a9a1a0a1b9c1aDa0a.k0a1b9a0c5bDc0b.j0a1a"
      "9b0a.a0a5cDb9a0a.j0a1b9a0a.b0a5aDa1a9c0a.i0a1c9a0a.b0a5a9a1a9b0a.j0a1a9b0a.c0a1a9a1b0a.j0a1a3b0a.b0a1a9a1b0a.l3c0a.a0a1c9a1a0a.k0a3a9aFa3a0a3bDa9a1a0a"
      ".l0a3a9aBa9a0a1a5aDc1a0a.l0a3aBb0b5aDc3b0a.k0a3aBa9a0a.a0b5a3c0a.k0a3aBb0a.c0a1a3aFa0a.k0a3aBa9a0a.d0bFa0a.k0a3aBb0a.f0a.m0aFa0a.z.k" },
    { 24, 30, 8, 4,
      ".d0a.v0a3a0a.g0e.a0b.f0a3b0a.e0a3b0a5aDa0b3a0a.e0a3b0a.e0a3c5aDc3a0a.f0a3a0a.b8a0b5a0a1a5aDd0a.g0a1a9a0c1a5eDd0a.h0a1a9a0c3a5bDa5bDc0a.h0a1b9a0a1a0a3a"
      "5cDc0a.j0a1b9a0a3d5d0a.k0a9a1a9a0a3f0a.l0a1a9a1a9a1b3c0a.n0a1a9d1b7a0a.n0a1b9f0a.n0a1a9a1a9b8a1a9a0a.m0a5a0b9b8b1a9a0a.k0b5cDb1a8b1a9a0a.j0a9a1a5bDa5a"
      "Db0a1b0a.j0a1b9a1a5bDa5a0b1a9a0a.j0a1a9a1c5aDa0a.a0a1b0a.k0a1a9a1a0c.a0a8a0c.k0a1c9a1a0a.a0a3c0a.l0a1c9a1a0b3a9a3a0a.m0a1aDb3b0a9b3a0a.l0a1aDc3a0a3aBb"
      "0a.l0a1aDd5a0a3aBa9a0a.l0a3bDa5a0c3aBb0a.k0aFb3a1a0a.b0a3aBa9a0a.k0aFa0c.c0a3aBb0a.l0a.g0aFa0a.z.g" },
    { 32, 29, -8, 1,
      ".z.z0a.z.d0a5a.z.c0a5a0a.f0a.v0a5b.fDa0a.i0a.i8a0a3c.fDb0a.g0a.a0a.g0c3c.fDb0a.h0a.d0b.b0a1a3d.f3b0a.g0fBb0a.b0a4d.f3a0a.g0a9aBa9aBa9a3bBb0c1a3c0a3a9c"
      "0c.h0a9a3c0e9a1a9a1a0c1a9a1a9d0a.g0a3a0cFa3c1f0c1c9a1a9b0a.f0b.c0aFa3b0a1a0e.b0a1c9a1a9a0a.l0a9bBa0a.h0b1b9b0a.m0c.j0b9a1a9b0a.x0a5aDa0e.w0a1a5cDc0a.v"
      "0a1a9a5bDa5aDb0a.v0a1b9a1a5aDb0a.v0a1b9a1c0b.w0a1a9a1a9a1a0a.y0a1b9a1a0b.z0a1b9a1a9a0a.y0b1b9a1b0a.z0a1a5aDa5a3a0a.y0a5aDc1a0a.x0a1a3aDc0a.x0aFa3c5a0a"
      ".y0aFa0d.d" },
    { 32, 31, 0, 0,
      ".z.p0d.z.a0a3b0c.z0a1a3aDc0a.x0a1a0a5aDaEa1aDa0a.w0a5bDe0c.j0a.i0a5bDc3d0a8a0a.h0a.a0a.h0a5aDa5a3f0c.c0b.d0a.i0a5a3j0a.b0aBb0f.h0a1a3f4c0a.b0aBb3b9aBa"
      "9aBa9a0a.g0f1a3d0h3c9a0a.g0a1b9l1a3cFa0c3a0a.g0a1a9c1a9a1a9a1f0a3bFa0a.c0b.f0a1b9b8a1d0fBa9b0a.l0a8a1b9a1a8b0b.f0c.m0a1d9a1a0a.x0a5b1a9b0a.y0a5aDd0a.y"
      "0a8a5bDc0a.x0a8a5bDa1a9a0a.y0a8a5a1a9a1a9a0a.y0a1a0a1a9b0a.y0b1c9a0a.x0a1b9a1a9b0a.w0a1a9b1a9a1a0a.w0a3bDa1c0a.x0a1a5aDc0a.z0a5aDc1a0a.z0a5b3b0a.z.b0a"
      "1a3aFa0a.z.b0bFa0a.s" },
    { 24, 32, 0, 0,
      ".h0b.a0e.a0c.k0a1a3a0a5a3d0a3b1a0a.j0a3c5f3c0a.j0a3b8a5cDa5d0b.k0a8a5cDa5aDb5b0a.l0a8a5bDa5aDd0a.m0a8a5cDa5aDa5aDa0a.n0a5dDa5aDa5a0a.n0a3a5f3a0a.n0a1a"
      "3f0a.p0a1a3d1a0a.p0h.p0a1a9a1a9c1a0a.n0a1a9a1a9e0a.n0a1b9g0a.m0a8a1b9c8a9b0a.m0a1b9a1a9b8a1a9b0a.l0a1c9c0a1b9a0a.l0a1d9b1a8a1b0a.l0a5cDd0a1a9a0a.l0a5b"
      "Da5aDc0a3b0a.l0a5aDa5aDb5aDa0c.m0a1bDb5aDa5aDa0a.n0a1a9b5c1b0a.n0a1d0a1b9a0a.n0a1b9b0a1c0a.o0a1b9b1a3b0a.o0a1d5a3a1a0a.o0a1a3c0a.q0aDb5a3c0a.p0aDc5a3a"
      "1a0a.p0a5a1a.l" },
    { 24, 32, 0, 0,
      ".k0e.a0b.m0c3e0a1a3a0a.k0a3a1a5b3d5a3b0a.k0a3b8a5g0b.k0a3b8a5eDa5a0a.m0a8a5cDa5aDa5aDa0a.m0a8a5dDc5a0a.m0a8a5cDa5aDa5aDa0a.n0a8a5f3a0a.n0a1a3g0a.o0a1a"
      "3e0a.p0h.o0a8a1a9a1c9a0a.o0a1c9a1a9a1b0a.m0a8a1d9c1a0a.m0a1b8a1c9a1a8a0a.l0a8a1b0a1b9a1b0b.l0a8a1b0a1c9a1a0a.m0a8a1a8a0a1e0b.l0a1b0bDa1dDa1a0a.k0a3b0a"
      "8a5cDa5aDa1a0a.l0c5cDa5aDa5a3a0a.m0a8a1a5cDb5a0a.n0a8a1b5c9a1a0a.n0a8a1b0a1c9a0a.n0a8a1b0a1b9a1a0a.n0a5a3b8a1c0a.o0a3b1a8a1c0a.r0a1a3b1a0a.r0a3cDa1a0a"
      ".p0a1a3b5aDb0a.q0d5aDa0a.e" },
    { 24, 32, 0, 0,
      ".h0b.a0e.p0a1a0a1a3a1a3b0d.l0a3a1a5a8a5d1a3b0a.k0a1a3a1a5a8a5c3b0b.l0a1a5a8a5e0b.m0a5a8a5g0a.m0a1a5a1a5f0a.m0a5a1a5a8a5d3a0a.m0a1a5a1a5a8a5a8a3a0a.o0a"
      "1a3a1a3d0a.o0a1d3a1a0a.q0g.p0a8a1e8a0a.n0a8a1a8a1e0a.n0a1a8a1a8a1e0a.m0a8a1a8a1c8a1b0a.m0b8a1a8a1b0a8a1a9a0a.m0a1a8a1c0a1a8a1a0a.m0a8a1a8a1b0a8a1a9a0a"
      ".m0a5a8a5c8a0a1a3a0a.l0a5a8a5e0a3b0a.l0a8a5a8a5d0c.m0a8b1a5c0a1a0a.n0a8a1c8a0a1a0b.n0a8b1b0a1a0a1a0a.n0a8a1c0b1a0b.o0a1f5a0a.o0a8a1d3a1a0a.o0a1a3b1a0a"
      ".q0a1a5a3c0a.q0a5a1a5a3b1a0a.p0a1a5a0d.h" },
    { 24, 32, 0, 0,
      ".k0e.a0b.m0c1a3a1a3a1a0a1a3a0a.k0a1c3d5a1a3b0a.k0a8a1a5a1a5a8a5a8a5b0b.k0a1a5a1a5a8a5e0a.m0a1a5a1a5a8a5c1a0a.m0a8a1a5a8a5e0a.m0a1a5a1a5a8a5a8a5a1a0a.n"
      "0a1a5a1a5a8a5a1a5a0a.n0a8a1a5a1a5a1a5a1a0a.o0a8a1c3a1a0a.p0h.o0a8a1a8a1a8a1a8a0a.o0a1a8a1a8a1a8c0a.m0a1a8a1a8a1a8a1a8b0a.m0a8a1a8a1a8a1a8c0a.l0a8a1a8a"
      "0a8a1a8c0b.l0a1a8a1a0b8a1a8b0a.m0a8a1a8a0a8a1a8c0b.l0a1b0c5a0a5a0b1a0a.k0a1a3a0b8a0a8a0a5a0a3a0a.l0c8a0a5a0a8a0a5a0a.n0a8a0a8a0a8a0a5a1a0a.n0f1c0a.n0a"
      "8a0a1a0a1a0a1b0a.n0f1c0a.n0a1a0a1a8a1c0a.o0a5a1a3a8a1b0b.r0b1a0a1a0a.r0a1a0aDa5a1a0a.p0a1a3a1a3aDa5a0a.q0b3aDa5aDa0a.e" },
    { 24, 32, 0, 0,
      ".i0a.a0f.o0a1a0a5a8a1a8a1a0d.l0a8a1a8a0a8a5a8a5a8a1a8a0a.k0a1a8a0a8a5a8c5a3a1a0a.l0b8a0a8a5a8a5a8a0b.m0a8a0a8a0a8a5a8a5a8a0a.m0b8a0a8a5a8a5a8a0b.m0a8a"
      "0a8a5a8a0a8a5a8a0a.n0a8a0a8c5a8a0a.o0b8a0a8a1a8a1a0a.o0a8a0a1b8a0b.p0h.p0b8f0a.n0b8a0a8e0a.n0a8a0a8a0a8e0a.m0b8a0a8a0a8d0a.m0c8a0a8b0a8c0a.m0g8b1a0a.m"
      "0a1b0a1b0a8a1a8a0a.m0h8a1a0a.l0b8a0a5a0d1a8a0a.l0a5a0i.m0b5a0a8a0e.n0c5a0a5a0d.n0b8a0a8a0a8a0c.n0a8a0h.o0a8a0a8b0d.o0b8a0a8a0d.o0c1a0b.q0c5a0a1a0a.q0b"
      "5a0a8a0a8a0a.p0b8a0d.h" },
    { 16, 37, 0, 0,
      ".f0b.nFa3a0a.m8a3b0a.j0c3b0a.jFa3a0d.j8a3b0a5b0c.a0a.e0a3b0a1a5aDa3a0b3a0a.d0a3a1a0aEaDa3c1a0b.d0a1a9a0a5a0b3c0a.e0a9a1a0a5a0a1a3a0a3a0a.e0a1a9a0a5a0c"
      "3b0a.e0a9a1a0a5aDb3b0b.e0a1a9a0a5bDc0a.f0a1b0a1a5bDa0a.g0a1a9a1a0d.i0a1a9a1a9a1b0a.h0a1b9a1a9b0a.h0aEa1b9c0a.h0a1b9a1a9b0a.h0a5b1a9c0a.h0a5cDc0a.h0a5e"
      "Db0a.h0a5cDc0a.h0a1bDb5aDa0a.h0a1c9a0a1a0b.g0a1b9a1a0a9a1a3a0a.f0a1c9a0a1aDa3a0a.f0a1b9a1a0a1aDa5a0a.g0a1b9a1a0a5a0a.h0a1d9a0a.j0a1d0a.k0a1aDa5a0b.j0a"
      "1aDb1a0a.j1aDc0a.j0a3a5aDa0a.j0a7a1a3a0a.j0aFa0c.e" },
    { 16, 37, 0, 0,
      ".l0d.k0a3bFa0a.k0a3aFa0a.j0d8a.i0b3a0a3b0a.d0eDb0a3bFa0a.c0a3a0b5bDa1a0a3a0b.e0b3b5bEa0a1a0a.f0a3a1a3b0aDa9a1a0a.f0a3a0a3b0aDa0a1b0a.e0a1a3a0bDb0a1b0a"
      ".e0b3a5bDa5a0a1b0a.f0a5d0a1c0a.g0a5c0a1c0a.g0e1b8a0a.g0a8a0a8a1cEa0a.g0b8a1a8a1c0a.g0c8a1cEa0a.h0a8c1c0a.h0a5a8a1c0a.i0a5dDb0a.h0a5cDc0a.f0c5dDb0a.e0a"
      "8b0b5a1cDa0a.d0a1a8a1a8a0a1b9a1b0a.c0a1a5a1a8a1a0a1a9a1a9a1a0a.c0a5aDb1a0b1b9a1a0a.d0aDb5a0c1a9a1b0a.d0a1a3a0a.a0a1c9a0a.f0aFa0a.a0a1b9a1a0a.g0a.a0a1b"
      "9a1a0a.i0a1a5aDa1a9a0a.i0a1aDc1a0a.j0a5aDb1a0a.k0a1a3aFb0a.k0cFa0a.n0a.f" },
    { 24, 18, 0, 0,
      ".a0e.r0aFa3d0c.b0a.l0a3d0a3a1a0c1a0a.l0bFa0c3a5bDc0b.l0bFa3a0a5a1aEaDb3a0a.m0a8a3b5bEa5aDa3a0a.n0a3b8a5bDb0a.a0b.l0a3b0a1a5bDa5a0a9a3a0a.k0a1a9b0a1a3a"
      "5a0a5a1a3a0a.l0a1b0e5a1a3a0a.l0a1a9a1a9c0aDa0f.i0a1b9a1a9a0bDa0b1a3b1a0a.i0a1b0c5a9c5aDc0a.j0c1b9a1a9b1a5aDb0a.k0a1d9a1c5a3b0a.l0a1f0cFa0a.m0a1c0b.c0a"
      ".o0c.i" },
    { 24, 16, 0, 0,
      ".i0h.n0b9e1a3aDa0a.k0c5b9a1a9a1aDc5a0a.j0a3b0b5a9a1b5aDb3a0a.i0b1a3a5aDa0d1a5a3b0a.h0a1a0a5aDc3a0a5a0dFa0a.h0b5aDe3a0b.c0a.h0a1a0aEa5aDb5a0a3a0aDa0a.j"
      "0a1a0a1a5b1aEa0c1aDa0b.h0a3a0a1a3b5d0a1b0a1b0a.g0aFa3a8a0a3d0a1a0a1a9a1a9a3a0a.g0d1a3a0b8b9a0a1a9a1aDa0a.j0d1b8a1a0a1cDa0a.k7a3c1b9a0a1b5aDa0a.k0bFa3b"
      "1a0a.a0a3c0a.m0d.c0aFa0a.g" },
    { 24, 21, 0, 3,
      ".m0b.a0b.r0b3a0a5aDa0a.q0a1a3a5aDc0b.p0a5aDd3b0a.n0bEa5aDa5bDa3a0a.k0d1a5bEa1aEaDa1a0a.i0b9b0a1a3a5dDa5a0a.i0a1a9a1a9a0b3c5c0a.i0a1e0a8a0a3c0c.h0a3a1c"
      "0h9b0a.h0a3bFa0c3a0a5aEa1a9a1a9b0a.g0aFa3a0a.a0b1a0b1aEa1a9a1a9a0a.h0b.c0a1b3a0a1a0a1a9b0a.m0a1c0c1b9a0a.n0c.b0a1a9b0a.s0a1b9a0a.s0b1b0a.s0a3a0c.r0aFa"
      "3c0a.s0a3aFa3a0a.t0c.d" },
    { 16, 27, 0, 5,
      ".b0b.a0e.a0b.d0a3a1a0aDe0a1a3a0a.c0a3a5cDe3b0a.c0b5aEa1a5aDa5a1aEaDa0b.d0a5aEa1aEa5aEa1aEaDa0a.e0a5fDc0a.e0a5b3eDb0a.e0b3b0b8a3b0a.f0b3b0c3b0a.g0a3g0a"
      ".f0c3a4c3a0a.f0a1b9a0e9a0b.c0a1b9a1a9bEa1a9d0a.b0a1a9a1a9a0aEc1a9a1a9b0a.a0a1b8a0a1d9a0a9a1a9a0a.a0a1c0dEa1a0b9c0a.a0a7a3bFaBa0aDb0a.a0a9b0a.a0a3aFa3a"
      "0a5a0aDb0bFa3b0a.b0c9a1a0a5a1a0a.a0a3b0a.b0a1c9a1d0a.a0a7a0a.b0a1b9b0a1c0a.b0a.c0a1a9a1a9a0d.g0a1b9b0a.j0a5bDb0a.i0a3aFbDa5a0a.i0a3aFa3a1a0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0e1a9a1a9a1a9a3c0a.h0a1a5a0a1a3a0a1c9a3cFa0a.f0b3a5bDa3b0e7a0c.g0a3b5aDc0b.d0a.j0b1a5aDc1a0a.o0cDaEa1aDa3b0a.n0a5bDaEaDa3d0a.m0a5aDc3c0a8a0a.n0a"
      "5b3c1a0c.o0dFa0a7a0a.m0a.a0a8a1c3c.m0a1a0b8a1d3a0a.l0a1a3a5a0a7a1a0b8a0a.m0a1aDa1b0a1a8b0b.n0a5aDa1a0a1c8a0a.p0b1d0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a1aDb1a0d.o0e1c9a0a.m0b1a3a0c1c9a0a.k0a5bDa3b0a1a0e.j0a5aDd0a1a0a1c0a.j0a1a5bDd0a1b0a9a1a0a.i0a3b5bDbEa0a1a0b3b0a.h0eEa1aDb3a0c3b0a.g0a1a0a1a0a"
      "5aDc3c0aFa0a7a0a.f0a1aDa0d5a3c0a8a0c.a0a.f0aDb0a1a8b0b3b0b.k0aDb0a1a8a1a0e.l0a5a3b8a1a0a1b3b0a.m0a1aFa0a1b0a7a0b.oFa0d.a0a.j" },
    { 24, 21, 0, 3,
      ".h0b.t0c3a0a.q0bDb3b0a.p0a5bDc5a0a.o0a3a5cDbEa1a0a.n0a3bEa1aEaDb3a0d.k0b5aDd3c0a1a9a0b.k0aDb3d0b9a1a9b0a.k0b1a3b0a8a0a1c9a1a0a.i0a1b0h1b9a3a0a.g0a1a9a"
      "1a9a1aEa1a0a5a0cFa3b0a.g0a9a1a9a1c0b1a0b.a0a3aFa0a.g0a1a9b0a1a0a5a1b0a.c0b.h0a1b9a0c1c0a.m0a1a9b0a.b0c.n0a1b9a0a.s0a1b0b.t0b3a0a.s0a3cFa0a.r0a3aFa3a0a"
      ".t0c.q" },
    { 16, 27, 0, 5,
      ".c0b.a0e.a0b.d0a3a1a0aDe0a1a3a0a.c0a3a5cDe3b0a.c0b5aEa1a5aDa5a1aEaDa0b.d0a5aEa1aEa5aEa1aEaDa0a.e0a5cDf0a.e0a5b3eDb0a.f0a3b0b8a3b0b.f0a3b0c3b0b.f0a3g0a"
      ".h0a3a4c3a0c.e0b1a0e9c0a.c0a1a9a1a9a1aEa9b1a9c0a.a0a1a9a1a9a1aEc0a9a1a9b0a.a0a1c0a9a1d0a8a1a9a0b9a1a9a0b1aEb0c1a9b0b1b0a.a0a5aDa5bFa3b7a0a.a0a3bFa0b5c"
      "0b3aFa3a0a.a0a3b0a.a0a1a5a0a1b0c.b0a7a0a.a0a1f9b0a.c0a.b0a1c0a1a9a1a9a0a.g0d1b9b0a.j0a1a9c0a.j0aDb3b0a.j0a5a3aFb3a0a.j0a1a3aFa3a0a.k0d.b" },
    { 24, 29, 0, 3,
      ".z.g0b.a0b.r0a3b0d.r0a3b5aDb0a.p0a1a0a5aDaEa1aDa0a.b0b.k0a5cDe0b7a0a.j0a5cDe3b1a3a0b.i0a5cDa3e1a0bFa0a.i0a5c3c4b9a3a0d.j0a1a3e9d0b.k0a1b9a1a9a1b9a0b7a"
      "0a.k0a1a9a1a8a1b0b.a0a7a0a.k0a1c8b0b.b0a7a0a.k0a1d9aEa0a.b0a7a0a.k0a5b1a0d.b0a7a0a.k0a5cDc9a0a.a0a7a0a.l0a5bDa1a9c0b7a0a.l0a5c1c9b0a7a0a.m0a5b0a1a9c0a"
      "7a0a.n0c1b9b0a7a0a.p0a1a9a1a9a0a7a0a.p0a1b9b0a7a0a.p0a1aDa5a9a0a7a0a.p0a5aDc3aFa7a0a.p0a1a5a3a1a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".z.g0b.a0b.r0a3b0d.r0a3b5aDb0a.p0a1a0a5aDaEa1aDa0a.b0b.k0a5cDe0b7a0a.j0a5cDe3b1a3a0b.i0a5cDa3e1a0bFa0a.i0a5c3c4b9a3a0d.j0a1a3b9g0b.k0a1a0b1a9a1a9a1a0b"
      "7a0a.k0a1a9a1a9a1a9a0b.a0a7a0a.l0a1a9a1b0b.b0a7a0a.l0a1d0e7a0a.l0a1c0aDa9c0a7a0a.m0a1a5bDa1a9a1a9a0b.m0a5c0a1b9b0b.n0a5c0a1b9a0b.n0a5b0a1b9b7a0a.o0c1a"
      "9b0a7a0a.p0a1aDa5a9a0a7a0a.p0a5aDc3aFa7a0a.p0a1a5a3a1a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".z.h0b.a0b.r0d3b0a.p0a5aDb3b0a.l0b.b0a5a1aEaDb0a3a0a.k0a7a0b5cDe0a.j0b3a9a3b5cDe0a.i0aFa0b9a3eDd0a.i0d3a1a4b3cDc0a.j0b1d3e9a0a.k0a7a0b1a9b1a9a1a9b0a.k"
      "0a7a0a.a0b9b8a9a1a9a0a.k0a7a0a.b0b8b9c0a.k0a7a0a.b0aEa1a9d0a.k0a7a0a.b0d9aDb0a.k0a7a0a.a0a1a5bDd0a.k0a7a0b1c9a5aDb0a.l0a7a0a1b9c5aDb0a.l0a7a0a1c9a0a5b"
      "0a.m0a7a0a1b9b0c.n0a7a0a1a9a1a9a0a.p0a7a0a1b9b0a.p0a7a0a1a5aDa9a0a.o0a7aFa3aDc5a0a.o0aFa0a9a3a5a9a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".z.h0b.a0b.r0d3b0a.p0a5aDb3b0a.l0b.b0a5a1aEaDb0a3a0a.k0a7a0b5cDe0a.j0b3a9a3b5cDe0a.i0aFa0b9a3eDd0a.i0d3a1a4b3cDc0a.j0b1g3b9a0a.k0a7a0b9a1a9a1a9a0b9a0a"
      ".k0a7a0a.a0b1a9a1a9a1a9a0a.k0a7a0a.b0b9b1a9a0a.l0a7a0e9d0a.l0a7a0a1c5a0a9c0a.l0b1a9a1a9a5aDb9a0a.m0b1b9b0aDc0a.m0b1a9b0a5bDa0a.n0a7a1b9b0a5b0a.n0a7a0a"
      "1b9a0c.o0a7a0a1a5aDa9a0a.o0a7aFa3aDc5a0a.o0aFa0a9a3a5a9a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".z.k0c.a0b.q0a1a3a0b3a0a.p0b3b0d.o0a5c0a3aDb0a.l0c5a1aEa5aDe0a.j0b1a3b5dDd0a.b0a.g0b3g5bDb0a.a0aFa0a.f0a1a3k0c3b.g0b4c3f0a9c3b.h0a1a3c0e9b1a0a3b.a0g9k"
      "1a0a.a0cFa3b1a9c1a9a1a9a1a9e8a0a.e0a3c1g9f0a.f0aFa3a0e8a1a9a1a9d0b.g0b.e0c9a1a9c0a.o0a1c9a1a9b0a.o0b1e0a.p0a5b1d0a.o0a1aDa5aDa5aDc0a.m0a1a9a5aDf0a.l0a"
      "1a9a1a9a5aDa5a0bDa0a.l0a1b9c5a0a5a1a9a0a.k0a1b9a1a9a1a0a1b9a1a0b.j0a1a9a1a9a1a0a.a0a1b0a9b0b.g0a1c9a1a0a.c0c1b9a1a0a.e0b1e0a.c0b5bDc3a0a.c0a3a5a8a1d0a"
      ".b0a7aFa3aDd5a0a.b0a7a3aDe3a0a.b0aFa0a3b5b0b.c0aFa0a5bDa5a3a1a0a.m" },
    { 24, 30, 0, 2,
      ".z.d0e.r0c1a3a0a.q0a5aDb3b0b.o0a5a1aEaDb0aDa0a.m0c5eDc0a.k0a8a0a3e5cDb0a.j0c3g5bDa0a.j0a1a3j5a0a.k0a4d3f0a.l0a1a3d0f.m0f1a9a1a9b0a.p0a1c9c0a.q0a1a9a1a"
      "9a0a9a0a.l0e1b9b0a9a0a.k0aFa3b1a9a1a9a1a0a1a9a0a.l0a3c1b0c1b0a.l0aFa0e1bDc0a.l0a.c0a5dDb0a.o0a5bDa5aDd0a.m0a1b9a5aDa5aDa0aDa0a.m0a1a9a1a9a5aDa5a0aDa0a"
      ".l0a1c9a1a0c9a1a9a0a.k0a1b9a1b0b1b9a0a9a0a.j0a1a9a1b0a.a0a1d9b0a.h0a1c9a1a0a.c0a5bDb1a0a.f0b1e0a.b0b1aDc5a3a0a.d0a3a1a8a1d0a.a0a7aFa3aDd1a0a.c0a7a3aDd"
      "3b0a.a0a.a0a3b5b0b.d0aFa0a5aDb5a3a1a0a.m" },
    { 32, 28, -8, 4,
      ".z.r0e.z0a3a0a3b0b.x0a5aDb3b0b.w0aEa5a1aEaDa0aDa0a.u0c5eDc0a.s0b8a0a3d5cDb0a.r0a1a0b3g5aDa0a.s0a1a3j0a.t0a4d3e0a.o0g1a3d0h.k0a3b9d1a9a0c1b9a1a9e0a.i0a"
      "3c1iEa1b9a1a9a1a9a1a9a0a.h0aFa3a8a7a0g8aEb1b0c1a9c0a.h0d.g0b1f0a1a9b0a.u0aEb1d0a1a9a0a.v0b8a1a5a0a3b9a0a.v0a5bDb0a7a3b0a.u0a1b5bDb0bFa0a.t0a1b9a1a5cDa"
      "0b.t0a1b9a1a9a5aDa0aDa0a9a0b.r0a1c9a1a0b1d9a1a0b.p0a1b9a1a9a0b1c9a1a9a3a1a0a.o0a1c9a1a0a.a0d5aDb3a0a.o0a1e0a.c0a1aDd0a.m0c5aDb5a0a.c0aFa7a3aDa5a0a.m0a"
      "7b3aDd3a0a.b0aFa3b1a0a.n0aFa0a3a5aDc1a0a.m" },
    { 24, 30, 0, 2,
      ".z.e0c.a0b.q0a3b1a0a3a0b.q0a3b0a5aDb0a.o0a5a0a5aDaEa1aDaEa0a.n0a5bDf0b.h0b.b0a5bDe3b0a8a0a.f0a3aFa0a.a0a5aDc3e0b3a.f0a3b0a.a0a1aDa3i0a.f0a3bFa0a.a0a1a"
      "3e4c0a.g0a1a0i3e0a.g0a1b9a1a9e1bEa9c1a0e.c0a1b9a1a9a1a9a1a9aEc9g3a0a.c0b1e9a1a9e1a9a1a9a1a3b0a.d0c1c9bEc8a0e3b0a.g0a1c9c1a0a.e0aFa0a.h0a1c9c0a.f0a.i0a"
      "1b9d0a.p0a5bDd0a.p0a5cDa5aDb0a.n0a5cDa5aDa9c0a.m0a8a5d9a1a9c0a.l0a8a1b0a1b9a1a9b0a.i0e8a1b0a1d9b0a.g0a1a3a8c1b0a.a0a1b9a1a9a0b.f0a3aDb1c0a.c0a1b9b1a0a"
      ".f0a5aDc1a0a.d0a1a9a1a9b0a.g0aDa5a3a7a3a0a.b0a1a3aDb5a3a1a0a.g0a1a3aFa1a0a.b0a3aDd3bFa0a.n0a1a5aDb5a1a3aFa0a.a" },
    { 24, 30, 0, 2,
      ".z.k0d.s0a3b0c.q0b3a1aDc0a.p0a5a0a5aDaEa1aDa0a.o0a5bDe0c.l0a5bDc3d0a8a0a.k0a5b0d3c0c.k0a5a0a3cFa0a3d0a.k0b1a3bFa0a3a4c0a.k0b1a9b3a0a3e0a.k0a1a9b0h.k0a"
      "1c9a0a1aEa0a.o0a1b9b0aEb0b.n0a1a9a1a9a0a9a0a3b0a.m0b9b0a9aEa0a3b0a.n0a1a0b9c0aFa0a.n0a5b1b9a1a0b.o0a5dDb0a.o0a5cDa5aDb0a.n0a1a5a0a5bDa5a9b0a.m0a1b0a5b"
      "1c9b0a.k0a1c9a0a1c9a1a9a0a.h0d1b9a1a9a0a1c9b0a.g0a1a3a1c9a1a9a0a.a0a1a9a1a9a0a.g0a3a5a1d0b.b0a1b9c0a.f0a5aDc1a0a.d0a1c9b0a.g0aDb3a7a3a0a.b0a1a5aDc1a3a"
      "0a.g0a1a3a7a3a0a.b0a3aDd3aFb0a.n0a1a5bDa5a1a3aFa0a.b" },
    { 32, 27, 0, 5,
      ".z.t0e.z0a1a0a3c0b.y0c3a5aDb0a.w0a5b1a0aDbEa1a.v0a5bDg0c.s0a5aDe3e0b.r0a5aDc3g0b.r0a5aDa3e4b3c0a.o0e1a3f4c0a.n0b9a1a9a1d9g0c.l0a1a9a1b8a1a9a1a9c1a9a1a"
      "9a1a9c0f.f0a1c8a1a9a1a9c1g9a1a9b3cFa.g0d1b9a1a9a1b0f1d3c0a.j0c1a9a1b8a0a.e0e3aFa0a.j0a5c0d.k0b.j0a5eDb0a.w0a5a0a5bDc0b.u0a1b0a8a5b1b9b0a.q0c8a1a9a1a0b"
      "1b9a1a9b0a.n0b8c1a9a1a9b0a1c9c0a.m0a1a3a8a1b9a0a9b0a.a0a1c9b0a.m0a3aDa1d.a0b.b0a1b9b0a.n0a5aDc1a0a.d0b1a9a1a9a0a.o0a5aDa3a7a3a0a.b0a1a3a5aDb5a3a0a.o0a"
      "1a3a7a3a0a.b0a3aDd3aFb0a.v0a1a5aDb5a1a3aFa0a.j" },
    { 24, 32, 0, 0,
      ".z.j0d.s0c1a3a0a.b0c.l0a5aDb3b0a.b0a3b0a.j0a5a0aFaDb0aDa0a.a0a3b0a.j0a5cDe0b3a1a0a.h8a0a3e5aDc0b1a9a0a.g0c3gDb0a1b9a0a.g0a1a3j0a1a9a0a.i0a4c3f0b1a9a0a"
      ".j1a3d8b1b8a1a9a0a.m0c1a9a1a9b0b.n0aEa1a8a1a9c0a.n0aEb8a0a8a1a9a0a.n0b1a0b1a9a1a9a0a.m0a3c1b9a1a9b0a.l0aFa3c1a9a1a9a0b.n0bFa0eDa0a.n0a5cDa5aDc9a0a.l0a"
      "1b5eDa9c0a.k0a1b9a1a5a0a5a1a9c0a.k0a1c9a0b1c9c0a.j0a1b9b0a.a0a1a9a1a9b0a.j0a1c9a0a.a0a1b9c0b.j0a1a9a1a9a0a.a0a1b9c1a0a.i0a1b9aDa1a0a.a0a1b9b3a1a0a.i0a"
      "5aDc0a.a0a1c9aDb0a.h0a3bDb5a0a.b0b5aDc0a.h0aFa3b5a0a.c0a3bDb5a0a.h0a7aFa0b.d0a7a3b5a0a.j0b.g0aFa0b.u0a.e" },
    { 24, 31, 0, 1,
      ".z.g0d.s0c1a3a0a.q0a5aDb3b0a.p0a5a1aEaDa5a0aDa0a.m0c5cDe0a.k0a8a0a3eDe0a.j0c3gDc0a.j0a1a3jDa0a.k0a4d3f0b.k0b4b3b0a8a1a9a8a1a9a0c.f0b9a0d1aEa1c9f0b.c0a"
      "1a8a1d0aEc1a9h3a0a.a0a3c0e1c9a1a9a1a0c9a3c0b3b0a.d0a1aEc9a1a9a0b.a0a3bFa0b7a0a.f0a1d9b1a0a.a0aFa0b.b0b.f0a1c5aDc0a.b0a.l0a5bDe0a.o0a5dDa5aDa9a0a.m0a1b"
      "5dDa1a9b0a.l0a1b9a5a8a5a1a9c0a.k0a1b9a1a9a0a8a1b9a1a9a0c.h0a1c9a0a.a0a1a9a1a9a1a9a1b0a.g0a1b9b0a.b0a1f3a0a.g0a1a9a1a9a0a.c0b1c5aDa0a.h0a1a9a1b0a.d0a5b"
      "Db0a.h0a1bDb0a.d0a5a3bDa0a.h0a5aDc0a.d0a3a7b1a.i0a3bDa5a0a.e0a7a0a.j0aFa3a1a0a.g0a.k0a7aFa0a.l" },
    { 24, 32, 0, 0,
      ".z.e0e.l0c.c0a3c0c.k3c0a.b0b1aDd0a.j3d0a.a0a5a0aDbEa1aDa0a.i3aFa0a7a0b5aDg0c.g0e5aDc3f0a8a0a.f1a9b0b5aDa3h0g.b0a1a9a0b5a3k0a9b3b0a.a0a1a9b0b1a3f4c0a1a"
      "9a1a3c0a.a0a1a9b1a0e1a3d0dFa8aFa0a.a0a1b9f1a0e.d0c.c0a1b9a1a9a1a9dEa9a0a.k0b1c9a1a9bEc0a.m0b1b9f0a.o0d9aEc0a.o0a5bDe0a.o0a5cDe0a.m0a1a5dDc9b0a.l0a1b9a"
      "5bDa5a9c0a.l0a1c9aDa5b1a9c0a.j0a1c9c0a1a9a1a9b0a.j0a1b9a1a9b0b1a9c0a.i0b1c9b0a.a0a1b9b0a.h0a1b9a1a9b0a.a0a1b9b0a.h0a1a3a1b9b0a.a0a1a3a1b9a0a.h0a3aDa1a"
      "9a1a0a.b0aDd0a.i0aDc1a0b.b0a5aDb3b0a.h0a5aDa3c0a.c0a5a3bFa0a.i0a5a3b7a0a.d0bFa7a0a.j0bFa0a.g0b.m0a.q" },
    { 32, 30, 0, 2,
      ".z.t0b.a0b.z0a3b0c.z0a3bDc0a.x0a1a0a5aDaEa1aDa0a.w0a5bDe0c.t0a5bDc3d0a8a0a.s0a5bDa3f0c.p0d5b3i0a.o0a1c0a1a3e4c0b.o0a1c8b0r.i0a1a8a1c9a1a9a1a9i3cFa0a.i"
      "0b1a9a1a8a9a1c9a1a9a1a9a1c3c0a.k0b1a9a1a8a0c1f0c3bFa0a.i0b5cDc0a.a0f.c0c.i0a1b5dDc0a.s0b1dDa5aDc1a9a0a.p0b1c9a1a9a1a5a0a5a1a9c0a.n0a1d9d0c5a1b9b0a.m0a"
      "1a3a1b9a1a9a0b.c0a1a9a1a9b0a.l0a5aDa5a1c0a.f0a1a9a1a9a0a.l0aDc1a0b.h0a1a9c0a.k0a5aDa3b0a.j0a1a9b0a.l0a1a3b0a.i0a1a3a1a9a0a.m0aFa7a0a.i0a3aDb5a0a.mFa7a"
      "0a.j0aDc3a0a.n0a.k0a5aDa3b0a.z.a0a1a3aFa7a0a.z.a0cFa0a.z.d0a.j" },
    { 24, 34, 0, 0,
      ".f0d.a0e.a0b.j0a3aFa0a3a0aDe0a3b0a.i0a3a0a3a5cDe3b0a.i0a3aFa0a5aEb5aDa5aEbDa0b.i0a3b0a5aEa1aEaDaEa1aEaDa0a.j0d5bDf0a.k0a1a0b5b3eDa0a.k0a1a9a0b3b0b8a3b"
      "0a.k0a1a9a0b3b0c3b0a.l0a1a9a0a3f0a.m0a1a9a1a0a3a4c3a0a.n0a1b8a0a3c0a1a0a.m0b1a9a1a0c1a9b0a.m0a1b9bEa9d0b.l0a1a9a1aEc9a1a9c0a.k0a1b9a1a9c1b9c0a.j0a1cEc"
      "9a0b1b9b0a.i0a1b9d1a0a.a0a8a1a9a0a.i0a5eDb0a.a0a7a3c0a.h0a5bDa5aDc0a.b0b3b0a.h0a1a5bDb5aDa9a0a.b0a7aFa0a.h0a1bDa5bDa1a9b0a.b0b.h0a1b9a1a5a0a5a1b9b0a.k"
      "0a1c9a0a.a0a1a9a1a9a0a.k0a1b9b0a.b0a1a9a1a9a0a.j0a1c9a0a.b0a1b9b0a.j0a1b9b0a.c1a3a1a9a0a.j0a1a9a1a9a.c0a5aDb1a0a.j0a1b9a1a0a.b0aDc3b0a.i0a1aDc0a.b0a5a"
      "Da1a3aFa7a0a.g0a3bDc0a.c0eFa0a.g0aFa3bDa5a0a.h0a.h0a7aFa1a0b.s0d.m" },
    { 32, 29, 0, 2,
      ".j0b.a0e.a0b.t0a3b0aDe0a3b0a.s0a3b5bDe3b0a.s0a5bEb5aDa5aEbDa0a.u0a5aEa1aEaDaEa1aEaDa0a.u0a5bDf0a.v0a5b3eDa0a.w0a3b0b8a3b0h.p0a3b0c3b0a1b9b3c0a.o0a3f0a"
      "1b9a1a9a0a3c0a.n0b3a4c3a0a1a9a1a9a0cFa0aFa0a.l0a1b0a3c0a1c0b.c0a.a0a.m0a1a9b0cEa1b0a.u0a1b9b1d0b.u0a1a9b1bEb1aDa0a.u0a1b9a1a0aDd9a0a.t0a1a9a1a0aDe9a1a"
      "0a.t0a1a9a0a5aDa5aDa1a9b0a.t0a9a0b5c1a9a1a9a1a0a.r0a1a8a3b0c1b9c0a.r0a1a0a3b7a0d1a9a1b0a.q0a1a0aFa0c.b0a1b9a1a0a.q0a1b0b.e0a1a3a1a9a0a.o0a1b9a1a0a.e0a"
      "Db5a1a0a.o0a1a5aDb0a.e0aDc3b0a.m0a3bDc0a.e0a5aDa5a3aFa7a0a.l0aFa3bDa5a0a.f0eFa0a.l0a7aFa1a0b.l0a.n0c.t" },
    { 24, 32, 8, 0,
      ".z.j0d.s0c1a3a0a.c0c.k0a5bDa3b0a.b0aFa3a0b.i0a5a1aEaDb0aDa0a.a0a3c0a.g0c3a5cDd0b3c0a.f0a8a0a3fDd0b9a0a.g0c3hDb0a1a9a0a.d0a.b0a1a3k1a9b0a.c0aFa0b.a0a4c"
      "3g0a9b0a.d0a3c0a.a1a3d0e9b0a.e0a3bFa0d1b9g0a.f0a3a7a0a1a9l0a.g0a1b9a1a9a1a9a1a9a1a9c0b.i0a1f9a1a9c0a.l0c8c1a9c0a.o0a5bDa5aDb0b.n0a1a5cDc0a.n0a1a9a1a5a"
      "Da5aDa0a.n0a1c9b5c0a.n0a1b9a1a9a1a0b.n0a1b9a1a9a1a0a.p0a1c9b0a.r0a1a9a1a9a0a.r0a1b9b0a.r0a1c3a0a.r0a8a5aDa3b0a.p0a1aDd3a0a.o0aFa3aDc5a0a.o0aFa0a1aDa5a"
      "0b.q0a.a0c.z.o" },
    { 24, 31, 0, 1,
      ".z.z.h0a.v0a5a.u0a5a1a.f0a.l0c3a5a.fDa0a.j0a8a0a3c.fDb0a.i0c3c.fDb0a.i0a1a3d.f3aDa0a.j0a4c3a.a0d.a3a0a.e0g1a3c0a3a9c0c.d0aFa3b9b1b9a1a0c1a9a1a9d0a.c0a"
      "8a3c1f0c1c9a1a9b0a.c0aFa3a0a1b0d.c0a1c9a1a9a0a.d0b.a0b.h0b1b9b0a.q0c9a1aDa0a.p0a5bDa5aDb0a.p0b5cDb0a.o0a1a9a1a9a5bDa0a.o0a1b9a1b5b0a.n0a1b9a1c0b.o0a1a"
      "9a1a9a1a0a.q0a1b9a1a0b.r0a1b9a1a9a0a.r0a1b9a1b0a.r0a1aDb5a3a0a.q0a5aDc1a0a.p0a1a3aDb5a0a.p0aFa3bDa5a0a.q0aFa0d.s0a.h" },
    { 32, 32, -8, 0,
      ".z.w0d.z.a0a3b0c.y0b3bDc0a.q0b.e0a5a0aDbEa1aDa0a.c0a.k0a3aFa0a.c0a5bDf0d3a0a.j0a3b0a.c0a5c3f0a8a0a3a0a.j0a3aFa0a.c0a5a3h0c3a0a.j0a3b0a.c0a3k0b.l0a8a0b"
      ".c0a3e4d0a.n0a1a0a9a0a.b0e3d0a.p0a1a9b0c8b1b0d.r0a1a9e1b9bEa9a0a.s0a1a9a1a9a1a9cEc9a0a.s0b1d9a1a9d0a.u0d1a9a1aEbDa0a.w0a1cDd0b.w0a5cDd0a.w0a5dDa9b0a.x"
      "0a5b1b9c0a.x0b1a9a1a9b0a.z0a1c9b0a.z0a1a9a1a9a0a.z0a1b9b0a.y0b1a9a1a9a0a.x0a1a5a1b9a0a.x0a3bDb8a0a.y0a1a5aDc1a0a.y0b5aDb3b0a.z0b1aFb0a.z.b0bFa0a.z.d0a"
      ".e" },
    { 32, 32, 8, 0,
      ".z.p0b.a0b.z0a3b0c.z0a3bDc0a.x0a5a0aDbEa1aDa0a.w0a5bDe0c.t0a5d3e0a8a0a.s0a5b3g0c.s0a5a3j0a.s0a1a3f4c0a.t0f1a3d0h.l0a1b9m3cFa0a.k0a1a9c1a9a1a9a1g3bFa0a"
      ".k0a1b9b8a1d0j.l0a8a1b9a1a8b0b.v0b1c9a1a0a.x0a1b9a1a9a0a.y0a5b1c0a.y0a8a5bDb0a.y0a8a5bDb9a0a.y0a8a5b9a1a9a0a.x0b5a0a1a9b0a.y0b1c9a0a.x0a1b9a1a9b0a.w0a"
      "1a9b1a9a1a0a.w0a3bDa5a1b0a.x0a1aDd0a.z0a5aDc1a0a.z0a5aDa3b0a.z.a0b1a3aFa0a.z.b0bFa0a.z.d0a.t" },
    { 24, 32, 0, 0,
      ".m0b.p0a.a0d1a3a0a.k0b.a0a1a0a5bDb3a0b.j0a3b0b3b5aDd0a.j0a3bFa0b3a5aEa1aDaEa1aDa0a.c0a.e0a3aFa0b.a0a5bDe0a.b0a3a0a.e0d.a0a5aDa3f0a.a0aFa0a.e0a1a9a0a.a"
      "0a5a3d0b8a3a0b3a0a.e0a1a9b0b1a3d0c3a0a.a0a.g0a1a9a0c3a4a0a3d0a.j0a1a9b1a0a1a3a4a0d.l0a1a9d8a0a4b3a0a.m0a1a9a1a9c0c9a.m0a1b9a1a9bEc9a0a.m0a1d9a1a9c0a.n"
      "0c1bEc9a0a.o0a1b9a0a9bDa0b.o0a5bDe0a.p0a5bDb1a9a0a.q0a5b1a9c0a.q0a5a9a1a9b0a.r0a1a9a1a9b0a.r0a1a9a1a9a0a.r0a1b9b0a.q0b1a9a1a9a0a.p0a1a5a1b9a0a.p0a3aDc"
      "8a0a.q0a1a5aDc1a0a.q0b5aDb3b0a.r0b1aFb0a.t0bFa0a.v0a.e" },
    { 24, 29, 0, 3,
      ".l0b.p0a.a0d1a3a0a.d0a.i0a1a0a5bDb3a0a.d0a3a0a.h0a3b5aDd0b.c0aFa0a.h0a3a5aEa1aDaEa1aDa0a.c0a3a0a.i0a5bDe0a.d0a.j0a5aDa3f0a.n0a5a3d0b8a3a0a.m0a1a3a0a3b"
      "0c3a0a.n0a3a4a0a3d0a.o0a1a3a4a0d9a.n0a1b0b4b3a0a9a.m0a1a9a1a9a1a0c9b.m0a9a1c9a1aEc9a.m0a1a9a1a0a1a9a1a9bDa0b.k0a1b9a0b1bDc9b0a.j0a1a9b0b5bDc1a9b0a.i0a"
      "1b9a0a.a0a5c1b9b0a.j0a1a9a0a.b0a5b0a1b9b0a.i0a1a9a0a.c0b1b9c0a.i0a1a9b0a.c0a1a9a1a9a0a.j0a1a3b0a.b0a1c9a0a.l0a3c0a1a3a1b9a1a0a.l0a3bFa0a3aDa5a8a1a0a.m"
      "0a7a0b1a5aDc1a0a.n0a.b0b5aDb3b0a.r0b1aFb0a.t0bFa0a.v0a.f" },
    { 24, 32, 8, 0,
      ".p0a.s0d3a0a.p0b5aDb5a0b.a0c.k0a1a0a3a1aDb0b.a0aFa3a0a.i0a5b0a3b0aDa0a.b0a3c0a.g0a1aEa5b0bDc0a.a0a3c0a.g5dDf0a.a0a1a9a0a.h3d5aDe0a.a0a1a9a0a.d0a.c3f5a"
      "Db0a.a0a1a9b0a.c0aFa0b.a4b3f0c1a9b0a.d0a3c0a1a3c0e1b9b0a.e0a3bFa0d1b9g0a.f0a3b0a1b9a1a9i0a.g0a1c9a1a9a1a9a1a9d0b.i0a1a9a1e9d0a.l0c8c1b9a0b.o0a5bDd0a.o"
      "0a1a5bDd0a.n0a1c5bDb0a.n0a1c9b5bDa0a.n0a1b9a1a9a1a0b.n0a1d9a1a0a.p0a1c9a1a0a.r0a1c9a0a.r0a1b9b0a.r0a1c9a0a.r0a1c3a0a.r0a8a5aDb3a0a.p0a1aDd3a0a.o0aFa3b"
      "Db5a0a.o0aFa0a1a3a5a0b.q0a.a0c.q" },
    { 24, 29, 8, 3,
      ".r0a.i0a.j0c3a0a.g0aFa0a.g0b5aDb0b.g0a3aFa0a.d0c3bDb0a.h0a3b0a.c0a5b0a3b0aDb0a.g0a3b0a.a0b1aEa5b0cDb0a.h0a1a9a0b5fDd0a.h0a1a9b0a3d5cDc0a.h0b1b9a3a4b3c"
      "5bDa0a.j0a1a9a1a9a3g0a.k0a1b9d3a0d.m0a1b9a1a9c1a9a1a0a.l0a1c9c1a9a1a9a1a0a.l0a1a9a1a9a1a9a1a9a1a9a0a.l0a1a0a9a1c8a1a9b0a.k0e9b0a8a1b9a0a.j0a1b5b0aDb0b"
      "1a9b0a.i0a1b9a5aDa5aDb0b9c0a.h0a1b9a1a9a5aDa5a0a.a0a1a9a0a.i0a1c9b1a0b.b0a1a9a0a.j0a1a9a1a0c.c0a1a9a0a.k0a1a9a1a9a0a.b0a3a0a8a0a.k0a1d0a.b0a3b0a.l0a8a"
      "5aDb3a0a.a0a7a3a0a.k0b1aDc3a0a.b0aFa0a.k0aFa3aDb5a0a.d0a.k0aFa0a1a3a0b.r0a.a0b.z.n" },
    // ---- skin 10: Vorticon ninja (Paso K4-75d: from the Vorticons levels of NetKeen) ----
    { 24, 32, 0, 0,
      ".g0b.e0c.l0c8a0f8b0a.j0b8c0a8d0b8a3a0a.i0a3a0b8b3e0c.k0a.a0b8a3aEb3aEa0a.o0b8g0a.n0b8h0a.m0c8h0a.m0c8e0c.m0e8b0d.k0l.k0b8b0a8b0e.l0a8b0c8d0a8a0b.j0a8e"
      "0a3b8a0a8c0b.h0b8c0a3d0b8a0a8b0a.g0c8b0b7a0a7a0bFa3c0a.h0fFa0aFa0c3c0a.j0c8e0bFa7a0a.k0a8a7e0b.a0b.l0b8b7b8b0a.o0b8b7a8a7a8a0b.m0c8g0a.m0b8i0a.l0b8d0a"
      "8d0a.l0a8d0c8d0a.j0b8c0b.a0b8c0a.j0b8c0a.b0b8c0a.i0b8c0b.a0c8c0a.i0b8c0a.b0b8c0b.h0b8c0b.b0c8d0a.g0b8e0a.b0c8d0a.f0b8f0a.k" },
    { 24, 30, 0, 1,
      ".z.i0c.a0b.a0b.n0a3a8b0a8b0a8a3a0a.m0c8e0b.p0b8b3c0a.o0c8b3aEb3a0a.n0b8h0b.l0b8i0b.l0a8h0c.k0c8f0d.k0c8b0g.l0b8d0e.l0b8f0a.o0b8f0a.n0b8b0a8d0a.n0b8b0a"
      "8d0a.n0b8b0b8b0a3a0a.m0b8d0c3a0a.n0b8b3c0b.n0d8a3c0a.o0a8a0a8a0aFa7aFa0b.n0b8a0e8b0a.l0e8f0a.l0b8h0a.m0a8g0b.l0c8c0d.m0b8a0a8d0a.o0a8c0a8c0a.o0a8c0a8b"
      "0a.q0a8c0b8a0a.j" },
    { 24, 29, 0, 2,
      ".z.i0c.a0c.a0b.m0a3a8b0a8c0a8a3a0a.m0b8f0b.o0b8b3c0b.n0c8b3aEb3aEa0a.m0b8h0a.m0b8i0a.m0b8f0c.l0d8d0d.k0c8c0f.j0c8e0d.j0c8h0c.i0c8c0a8e3c0a.h0b8b0b8fFa"
      "8a3a0a.h0b8a0b8f0a8bFa0a.h0f8e0a8a0b.j0a3cBa0a7a8c0b.l0aFa8aFa0a8b7c0a.n0c8b7a8a7a0a.k0g8e0a.j0d8b0b8f0a.i0b8d0c8f0a.h0b8e0c8e0a.i0a8c0b.b0b8d0a.i0a8d"
      "0a.b0b8c0a.j0a8c0a.c0b8c0a.k0c.c0c8d0b.o0b8g0a.d" },
    { 24, 32, 0, 0,
      ".z.f0c.a0b.a0b.n0a3a8b0a8b0a8a3a0a.m0c8e0b.p0b8b3c0a.o0c8b3aEb3a0a.n0b8h0b.l0b8i0b.l0a8h0c.k0c8f0d.j0d8b0g.k0c8d0e.k0c8e0a.o0b8f0a.n0b8b0a8c0a.o0b8b0a"
      "8c0a.o0b8b0a8c0a.o0b8c0b8a0a.o0c8b0d.p0d3c0a.o0e3c0a.o0a8b0bFa7aFa0b.o0c8a0c8a0a.l0e8f0a.k0b8a0c8e0a.l0a8b0b8d0b.n0d8c0a.o0c8d0a.p0b8d0a.q0a8d0a8a0a.q"
      "0a8f0a.q0a8e0a.m" },
    { 24, 29, 0, 2,
      ".z.h0e.r0a1a0a1a3a8a0a.q0d8c0a.q0d8b3a0a.o0d8c3aEa0a.m0c8h0b.k0b8j0b.j0b8i0c.k0b8g0d.i0f8a0g.h0c8g0eFa0a.f0b8k0a8a3b0a.f0b8a0b8k3aFa0a.f0b8a0b8c0b8d0c"
      ".h0d8c0g.k0c8d0e.m0b8d0a.q0a8a7d0a.q0b8c7a0a.q0b8e0a.m0d8c0a8c0a.k0c8e0a8d0a.i0b8f0b8d0a.i0b8e0d8c0a.i0b8c0b.b0b8c0b.i0b8b0a.b0b8f0a.i0a8b0a.b0b8g0a.i"
      "0b.d0b8f0a.c" },
    { 24, 31, 0, 0,
      ".z.c0c.a0c.a0c.l0a3a8b0a8c0a8b3a0a.l0b8f0c.n0b8b3c0b.n0c8b3aEb3aEa0a.m0b8h0a.m0b8i0a.m0b8f0c.l0d8d0e.i0d8c0f8b0a.g0c8g0e8a0b.f0b8c0b8d0e3b0a.d0b8b0d8d"
      "0b.b0a3c0a.c0b8a0a.a0b8f0a.b0aFa8aFa0a.c0a8a0e8f0a.c0c.d0c3b0b8b7d0b.i0a3b8aFa0a8a7b8a7b8a0c.h0aFa8a0d8c7a8a7a8a0b.i0b.b0b8c0b8c0b.k0c8c0c8b0b.k0b8c0d"
      "8c0a.j0b8d0a.a0b8c0a.h0c8d0a.a0c8b0a.h0b8e0a.a0c8c0a.h0a8e0b.a0b8b0b.i0a8c0c.b0b8c0b.h0a8d0b.c0a8d0a.i0a8d0a.d0b8b0a.j0a8b0a.f0c.l0b.r" },
    { 24, 31, 0, 0,
      ".b0c.b0d.a0d.j0a8b0b8d0a8c3a0a.i3b8i0a3a0a.k0b8c3e0b.m0b8b3aEb3aEa0a.n0b8h0a.n0b8h0a.m0c8h0a.m0c8g0a.l0g8c0b.j0b8a0b8b0i.f0b8h0e8c0a.d0a8c0c8f0d8a3b0a"
      ".c0a3cFa0c8e0e3c0a.b0a3bFa0a.a0c8e0b.a0aFa0aFa0a.b0aFa0b.c0b8e0b.b0a.a0a.d0a.d0b8a7f0b.m0b8c7b8d0b.j0a8e7a8a7a8e0a.i0a8d0b8g0a.f0c8e0d8e0a.e0b8f0f8c0a"
      ".e0b8d0d.b0b8c0a.f0a8b0f.b0b8c0b.f0a8b0d.d0b8d0b.e0a8c0c.e0b8d0a.f0a8b0c.f0b8c0a.f0a8c0b.h0c.h0a8b0a.u0b.z.q" },
    { 24, 31, 0, 0,
      "0c.b0d.a0d.j0a8b0b8d0a8c3a0a.i3b8i0a3a0a.k0b8c3e0b.m0b8b3aEb3aEa0c.l0b8j0a.l0b8e3c0c.k0c8c3a4d3a0a.l0c8a0a4d3a0a.b0c.g0n3bFa0a.e0a8a0b8d0e8b3cFa0a.c0a"
      "8c0b8c0d8a0a8b3a0b.d0a8c0b8d0h.f0a8d0b8c0d.e0c.b0b8a0a3b8a0a8b0c.c0g.b0b3d0a8c0e8a0c3a0b.c0b7a0a7a0a7c8c0a8a0b3b0b.e0aFa0aFa0a7a8e0c3c0a.f0d8c0a8a0h.f"
      "0d8d0h.g0b8g0d.k0a8b0b8c0b.n0a8a0h.n0a8a0g.o0a8b0d.q0a8c0b.r0a8b0c.s0d.z.z.z.k" },
    { 24, 32, 0, 0,
      ".g0c.e0b.m0a8b0f8a0c.j0a3a8a0c8c0a8c0b.j0c3e8b0b3a0a.l0aEa3aEb3a8b0a.a0a.l0c8f0a.m0b8h0a.l0b8h0b.l0c8g0a.m0d8d0c.n0l.m0e8b0a8b0b.j0b8a0b8c0c8b0a.h0c8b"
      "0b3b0c8c0a.g0b8a0a8a0b3d0b8c0a.g0a3cFa0b7a0a7a0b8c0b.g0a3c0cFa0aFa0b8b0b.i0a7aFa0c8d0c.l0b.a0a8a7e8a0a.o0b8a7b8c0a.n0b8a7a8a7a8c0a.n0b8h0a.l0b8i0a.l0b"
      "8c0b8d0a.k0b8c0d8c0a.k0b8c0a.a0b8d0a.j0b8c0a.b0b8c0a.j0b8d0a.a0c8c0a.i0c8c0a.b0b8c0a.h0c8c0b.b0c8c0a.f0b8e0a.b0c8d0a.o0b8f0a.d" },
    { 24, 30, 0, 1,
      ".e0c.a0c.p0a3a8b0b8b0a.p0d8b3b0a.n0b8d0d.n0a3c8a0a8a0a.o0a8aEb3a8d0a.l0b8j0a.j0b8k0a.j0c8j0a.j0d8h0a.l0h8b0b.m0f8d0a.p0b8f0a.o0b8f0a.o0b8c0b8b0a.n0c8b"
      "0b8b0a.m0a3a0b8a0c8b0a.m0a3a0d8d0a.n0b3c8c0b.o0a3c8a0d.n0bFa7aFa0b8b0a.m0i8a0a.m0c8d0c8a0a.m0c8f0b.n0d8e0a.p0d8c0c.p0a8c0b8b0a.o0a8c0a8c0a.n0a8c0b8c0a"
      ".n0a8b0b8c0a.f" },
    { 24, 30, 0, 2,
      ".d0c.b0c.o0a3a8b0b1a8b0a.n0c8a0a8c3b0a.n0b8d0c.n0b3c8a0a8a0a.n0aEa3aEb3a8d0a.m0a8i0a.l0a8j0a.l0c8h0a.l0d8f0a.n0f8b0d.n0d8f0b.k0d8i0b.i0a3c8e0a8e0a.h0a"
      "3a8aFa8e0c8c0a.h0aFa8b0a8e0c8b0a.i0e8c0e8a0a.k0d8a7a0aBa3c0a.m0b7b8a0bFa8aFa0a.n0c8c0c.o0c8d0f.j0c8d0b8d0b.h0c8d0c8e0a.h0b8d0c8b0a8c0a.h0b8d0a.b0c8b0a"
      ".j0a8d0a.b0b8b0a.k0b8c0a.c0a8b0a.i0d8c0a.d0b.i0c8f0a.n0b8g0a.j" },
    { 24, 32, 0, 0,
      ".i0c.a0c.p0a3a8b0b8b0a.p0d8b3b0a.n0b8d0d.n0a3c8a0a8a0a.o0bEb3a8d0a.l0c8i0a.j0b8k0a.j0c8j0a.j0d8h0a.l0h8b0b.m0f8d0a.p0b8f0a.o0b8f0a.o0b8c0a8c0a.o0b8b0b"
      "8b0a.o0b8b0b8b0a.o0b8a0b8c0a.o0d8d0a.o0a3c8c0a.p0a3c8a0d.n0bFa7aFa0b8b0a.n0e8b0b.o0b8f0d.m0c8d0b8b0a.m0c8d0b8a0a.o0b8d0b.q0b8e0a.q0c8c0a.p0c8d0a.o0b8e"
      "0a.p0a8e0a.d" },
    { 24, 29, 0, 2,
      ".j0d.r0b8c3a0a.p0b8c3a0b.o0a3a0a8a0d.o0aEa3a8c0a8b0a.l0b8j0a.j0b8k0a.j0c8i0b.j0e8f0b.l0g8d0b.n0e8d0b.i0aFa0d.a0a8g0b.g0a3b8a0c8f0a8c0a.e0aFa3a8b0a8h0b"
      "8b0a.f0c8j0a8b0a.i0c8c0b8c0c.k0f8c0c.p0b8c0b.q0a7d8a0a.q0a7a8c0b.p0b8e0b.o0a8b0a8d0c.l0b8b0b8f0a.k0b8c0b8f0a.i0b8d0d8d0a.i0b8d0a.a0c8c0a.g0e8b0a.c0a8c"
      "0a.g0c8e0a.c0a8b0a.h0b8f0a.d0b.f" },
    { 24, 31, 0, 0,
      ".z.e0c.a0c.a0c.l0a3a8b0a8c0a8b3a0a.l0c8f0b.n0b3c8b0b.n0aEa3aEb3a8b0c.m0a8h0b.l0a8i0b.l0c8f0b.l0e8d0d.j0a8b0f8c0d.g0b8a0e8g0c.e0a3b0e8d0b8c0b.d0a3c0a.b"
      "0b8d0d8b0b.c0aFa8aFa0a.b0a8f0b.a0a8a0b.d0c.c0a8f0e8a0a.i0b7d8b0b3b0c.h0c8a7b8a7b8a0aFa8a3b0a.h0b8a7a8a7a8c0d8aFa0a.g0b8c0b8c0b.b0b.h0b8b0c8c0c.k0a8c0d"
      "8c0b.k0a8c0b.a0a8d0b.k0a8b0c.a0a8d0c.i0a8c0c.a0a8e0b.i0b8b0b.a0b8e0a.h0b8c0b.b0c8c0a.h0a8d0a.c0b8d0a.h0a8b0b.d0a8d0a.j0c.f0a8b0a.u0b.e" },
    { 24, 31, 0, 0,
      ".h0d.a0d.b0c.i0a3a8c0a8d0b8b0a.j0a3a0a8i3b.k0b3e8c0b.m0aEa3aEb3a8b0b.m0a8h0b.l0a8h0b.l0a8h0c.l0a8g0c.m0b8c0g.j0i8b0b8a0b.g0a8c0e8h0b.d0a3b8a0d8f0c8c0a"
      ".b0a3c0e8e0cFa3c0a.b0aFa0aFa0a.a0b8e0c.a0aFa3b0a.c0a.a0a.b0b8e0b.c0bFa0a.g0b7f8a0b.d0a.f0b8d7b8c0b.j0a8e7a8a7a8e0a.i0a8g0b8d0a.i0a8e0d8e0c.g0a8c0f8f0b"
      ".g0a8c0b.b0d8d0b.f0b8c0b.b0f8b0a.e0b8d0b.d0d8b0a.e0a8d0b.e0c8c0a.e0a8c0b.f0c8b0a.g0c.h0b8c0a.s0a8b0a.u0b.z.a" },
    { 24, 31, 0, 0,
      ".j0d.a0d.b0c.i0a3a8c0a8d0b8b0a.j0a3a0a8i3b.k0b3e8c0b.k0cEa3aEb3a8b0b.k0a8j0b.j0c3c8e0b.k0a3a4d3a8c0c.g0c.b0a3a4d0a8a0c.g0aFa3b0n.e0aFa3c8b0e8d0b8a0a.e"
      "0b3a8b0a8a0d8c0b8c0a.f0h8d0b8c0a.b0c.e0d8c0b8d0a.a0g.c0c8b0a8a3b0a8a0b.a0b3a0c8a0e8c0a3d0b.c0b3b0b8a0a8c7c0a7a0a7a0b.e0a3c0c8e7a0aFa0aFa0a.g0h8a0a8c0d"
      ".i0h8d0d.l0d8g0b.n0b8c0b8b0a.n0h8a0a.o0g8a0a.q0d8b0a.r0b8c0a.r0c8b0a.s0d.z.z.w" },
    { 24, 30, 0, 2,
      ".k0c.q0b.a0e.a0c.j0b1a0b8a0c8a0b8a3a0a.h0a1a3a8a0a8a0a8e0b3b0a.g0a3a0c8g0c1a0a.h0a.a0c8g0a.a0a.k0d8e0b.n0c8d0b.o0b8e0b.n0c8e0c.l0c8g0c.j0c8i0b.j0c8j0b"
      ".h0c8b0a8h0b.h0c8a0b8e0a8c0a.h0b8b0b8e0b8b0a.h0b8b0b8e0b8b0a.h0b8a0b8a7e0b8b0a.h0b8a3b0b7b8b0a3c0a.i0a3c0a8a7a8a7a8a0aFa3aFa0a.i0aFa3aFa0a8b0a8c0c.k0c"
      "8c0a8c0a.n0b8c0a8c0a.n0b8c0a8c0a.n0b8c0a8c0a.n0c8b0a8c0a.n0c8b0a8b0b.l0d8c0a8d0a.j0c8e0a8e0a.i0b8e0c8d0a.e" },
    { 24, 32, 0, 0,
      ".f0c.a0e.a0c.j0a8b0c8c0b8c0a.h0a1a8c0a8f0a8b1a0a.g0a3a0b8a3c8a3c8b0a3a0a.h0a.a0a8a3aEb3aEb3a8a0c.k0a8i0a.m0b8h0a.n0a8g0a.o0b8b0c8a0a.p0b8a0c8a0a.o0i.n"
      "0e8a0a8a0c.l0c8b0d8a0c.j0c8i0b.j0c8j0b.h0c8b0a8h0b.h0c8a0b8e0a8c0a.h0b8b0b8e0b8b0a.h0b8b0b8e0b8b0a.h0b8a0b8a7e0b8b0a.h0b8a3b0b7b8b0a3c0a.i0a3c0a8a7a8a"
      "7a8a0aFa3aFa0a.i0aFa3aFa0a8b0a8c0c.k0c8c0a8c0a.n0b8c0a8c0a.n0b8c0a8c0a.n0b8c0a8c0a.n0c8b0a8c0a.n0c8b0a8b0b.l0d8c0a8d0a.j0c8e0a8e0a.i0b8e0c8d0a.e" },
    { 24, 32, 0, 0,
      ".e0d.a0e.a0d.h0a1a8b0c8c0b8c1a0a.g0a3a0a8b3c8a3c0a8a0a3a0a.h0a.a0a8a3aEb3aEb3a8b0b.k0a8i0a.m0a8i0a.m0b8c0c8b0a.n0a8c0c8a0a.o0b8a0f.p0b4d3a0a.b0d.i0c3a"
      "4c3a0a.b0a3c0a.h0d3c0c.a0aFa3aFa0a.g0b8b0d8a0g.d0e8j0a8b0b.c0a8a3b0b8m0a.d0a3c0a8c0a8e0a8c0b.d0aFa3aFa0a8c0a8e0c8a0a.f0c8c0b8c7b8a0c.h0g8a7c8d0a.j0d7b"
      "8a7a0c8b0a.l0b8d0b8c0a.k0c8c0c8b0b.k0b8c0c8c0a.l0b8c0a.a0a8b0b.l0b8c0a.a0a8d0a.k0b8c0a.a0b8d0a.k0b8b0a.b0b8c0a.k0c8b0a.b0d.l0b8c0a.q0b8d0a.p0c8b0b.q0f"
      ".l" },
    { 24, 20, 0, 12,
      ".e0c.a0e.a0d.h0b8c0a8e0a8b1a3a0a.f0a1a3a8m3b0a.e0a3a0c8a3c8a3c8b0b1a0a.f0a.a0c3aEb3aEb3a8b0a.a0a.h0a3bFa0a8g0a.i0b8a3c0a8g0b.g0c3c7a0a8a0c8c0a8a0c.d0b"
      "8b0d8a0d8a0b8b0a3a0a.c0c8b0a8a0f8a0b8a0aFa3b0a.c0c8c0c8a0a8a0a8b0b3c0a.e0d8a0e8a0d7a3a0a.e0d7h8a0e.e0c8e7a8a7a8e0b.e0c8d0f8f0a.d0b8d0b.c0d8e0a.c0b8d0a"
      ".f0d8a0c.c0c8c0b.f0b8c0b.b0b8f0a.f0b8d0b.a0b8f0a.f0b8d0b.a" },
    { 24, 28, 0, 4,
      ".h0c.e0b.m0c8a0f8a0b.j0a3b0b8d0a8c3a0a.j0c3e8b0b3a0a.k0bEb3aEb8a0a.b0a.m0b8e0a.o0c8e0a.n0c8f0a.n0c8f0a.j0h8b0b8a0a.i0a3d0g8c0a.g0a3b0a3a0a8a0e8e0a.f0a"
      "Fa0bFa0f8f0a.g0a.b0a.b0b8i0b.l0b8d0a8a3d0a.l0a7e0a3a0a3c0a.j0b7b8dFa0bFa0aFa0a.h0b8a7a8a7a8d0a.a0a.a0a.h0b8c0a8e0a.l0b8b0c8d0a.l0b8c0b8e0a.l0b8c0b8d0a"
      ".m0b8a0c8d0a.k0c8d0c8b0a.j0b8f0b8d0a.i0a8d.c0b8d0a.j0a.f0c8c0a.r0b8c0a.c" },
    { 32, 24, 0, 1,
      ".i0c.a0e.a0d.p0b8c0b8d0a8b0a8a0a.n0a1a8b0a8k3b0a.m0a3a0c8a3a0a8c0a3a8b0b1a0a.n0a.b0a3aEb0a8a0aEb3a8a0a.a0a.r0b8h0a.d0a.j0a.a0a.c0c8g0a.a0aFa0aFa0b.g0a"
      "Fa0aFa0a.c0b8a0b8d0a.a0a3dFa0a.f0a3c0b.b0f8b0a.a0a8a3d0a.f0aFa3c8b0h8b0b8b0a3cFa0a.f0a3b8a0a8b0f8c0a8a0b8a0d.h0e8d0e8b0e.o0d8h0a.g0b.l0c7f0b.f0a8b0a.d"
      "0b.d0f7a8a0b8b0b.c0a8b0b.c0d.b0d8b7a8a7a8f0a.a0b8a0b.d0b8b0d8f7a8c0a8c0b8a0c.d0c8c0a8c0b8e0c8a0b8a0c.f0c8e0l8c0c.g0c8c0b.a0f.b0c8a0d.g0d8b0a.l0e.i0f.m"
      "0c.k0d.z.z.b" },
    { 24, 25, 0, 7,
      ".c0c.a0e.a0d.h0b8c0a8e0a8c0b.f0a1a0a8l0a3b0a.e0a3a0b8a3b0a8c0a3b0c1a0a.f0a.b0a3aEb0a8a0aEb3a0a.b0a.j0a8a3b8c3b8a0a.m0b8h0a.n0b8a0c8c0a.n0g8a0a.n0h8a0a"
      ".m0b8a0e8a0a8a0a.l0a8c0f8b0a.k0a8d0d8c0a.k0b8a0b8b0c8a0a.l0c8h0a.m0bFa0aFa3bFa8a0a.o0a3c8a3b0b.n0h8a0a.n0c8b0b8b0a.m0c8c0b8b0a.l0d8c0b8c0a.k0b8d0d8c0a"
      ".i0b8c0f8d0a.h0b8b0d.a0c8c0a.i0b8c0a.b0b8c0a.h" },
    { 32, 30, -8, 2,
      ".q0a.a0c.z0a8a0b8b0a.x0d8b3b0a.v0d8b0c.v0a3c8b0a8a0a.v0aEa3aEb8e0a.s0d8h0a.i0a.f0b.a0c8i0a.i0h8a0e8h0a.i0aDe5b0a.b0e8e0c.h0a5c0a5b0a5a0j8d0c.f0d8a0aFa"
      "3c0a8n0b.h8a0a.a0aFa3c0a8o0a.g0b.b0a5bDa0b8c0b8f0a8c0a.k0k8e0b8b0a.o0c.b0b8f0c.u0c8e0a.x0b8c7b0a.x0a7d8b0a.x0a7a8f0a.v0c8f0a.v0b8f0b.u0c8d0a8b0c.s0b8d"
      "0b8d0c.q0b8c0d8f0a.p0b8c0a.a0d8d0a.o0d8b0a.c0c8c0a.n0c8d0a.d0b8b0a.n0b8g0a.b0b8b0a.o0a8h0a.b0d.c" },
    { 32, 31, -8, 0,
      ".s0a.a0c.z0a3a0a8c0a.x0c8c3b0a.v0a8e0c.v0a3c8b0a8a0a.u0bEa3aEb8e0a.g0a.f0b.a0a.a0a8l0a.f0h8a0b.a0c8j0a.f0aDe5b0a.c0d8i0a.f0a5c0a5b0a5a0h8c0b8b0a.g0d8a"
      "0aFa3b0a8c0h8d0c.g8a0a.a0aFa3b0a8d0d8i0b.e0b.b0a5bDa0b8a0c8m0a.i0f.a0c8e0c8a3b8b0a.p0b8e0dFa8a3b0a.p0b8f0a.b0b8aFa0a.p0a8a7f0a.d0b.p0c8a7b8c0a.v0b8b7a"
      "8a7a8c0a.u0a8i0a.t0b8d0a8e0a.s0b8c0c8d0a.s0c8d0b8d0a.s0c8d0b8d0a.s0c8c0c8d0a.r0b8d0a.a0b8c0a.q0b8d0a.b0b8c0a.q0b8b0b.b0c8c0a.r0c.d0b8c0a.z0b8b0a.z.b0b"
      ".f" },
    { 32, 29, 0, 2,
      ".j0c.a0e.a0c.r0a8c0b8c0c8b0a.p0a1a8b0a8f0a8c1a0a.o0a3a0a8b3c8a3c8a0b3a0a.p0c8a3aEb3aEb3a8a0a.a0a.s0a8i0a.u0a8h0b.v0a8g0g.q0a8a0c8b0b8d3b0a.p0a8a0c8a0b"
      "8d0a3c0a.o0g8c0b.a0aFa0aFa0a.m0c8a0a8a0b8a0c.c0a.a0a.m0c8a0d8b0a.u0c8g0a.u0b8h0a.u0b8c0a8c7a0b.t0b8b0b7c8c0a.t0a8b0b8a7a8d0a.t0b8b0b8a0b8c0a.s0c3b0d8c"
      "0a.r0b8a0a5aDa8a0d8c0a.p0b8a0a5aDb3a0a.a0c8c0a.o0b8a0a5aDb3a0a.b0b8c0a.o0a8b0a5aDb0a.c0b8c0a.n0b8b0a5aDb0a.c0a8c0a.o0b8b0a5aDb0a.c0a8c0a.p0b8a0a5aDb0a"
      ".d0a8a0a.q0b8a0a5a0aDa0a.e0a.s0f.p" },
    { 24, 40, 0, -8,
      ".h0d.t0a5bDa0a.s0a5bDa0a.s0a5bDa0a.s0a5bDa0a.r0a3c7a0a.r0a3a5b7a0a.r0a3a5bFa0a.r0b3b0a.a0c.o0a8a7a3a0f.a0c.j0a8c0a8a0c8a0b8a3a0a.i0a8c0b8e0b3b0a.h0a8c"
      "0a8f0c1a0a.h0a8c0a8g0a.a0a.i0a8c0b8e0b.k0b8b0b8d0b.l0b8b0b8d0b.l0b8b0b8d0a.m0c8b0a8c0b.n0b8h0c.k0b8k0a.j0b8f0b8d0a.j0b8e0c8c0a.j0b8e0a.a0b8c0a.i0a8a7e"
      "0a.a0aFa3c0a.h0c8a7b8c0a.a0b3b0a.h0b8b7a8a7a8c0bFa3a0a.h0c8c0b8d0c.i0b8c0d8c0a.k0b8c0a.a0c8b0a.j0b8d0a.b0b8b0a.j0b8c0a.c0b8b0a.j0b8c0a.c0b8b0b.i0c8b0a"
      ".c0b8d0a.h0c8b0a.d0b8d0a.g0b8c0a.e0b8c0a.f0b8d0a.f0d.g0a8d0a.r0a8c0a.t0c.o" },
    { 24, 40, 0, -8,
      ".i0d.t0a5bDa0a.s0a5bDa0a.s0a5bDa0a.s0a5bDa0a.s0b5a7a0a.r0aFa3bFa3a0a.q0a3b5b3b0a.o0a3c5b3c0a.n0a3c0b3b8a0a.m0b8b0d8c0a.l0b8b0b8a0b8b0a.k0b8b0f8b0a.k0b"
      "8b0b8c0b8b0a.j0b8b0a8d0b8b0a.j0b8b0a8d0b8b0a.j0b8b0a8d0b8b0a.j0b8b0a8e0a8b0a.j0b8g0a8c0a.j0b8j0a.l0b8i0a.l0b8i0a.m0b8g0a.n0b8g0a.o0b8f0a.o0b8f0a.o0a8a"
      "7f0a.o0b8a7b8c0a.n0c8a7a8a7a8b0a.n0b8c0a8d0a.m0b8c0b8c0a.l0b8d.a0a8c0b.k0b8c0a.a0b8c0a.j0b8d0a.a0b8c0a.j0b8d0a.a0c8b0a.j0b8d0a.b0b8b0b.i0b8c0a.c0b8b0b"
      ".h0c8c0a.c0b8c0b.f0b8e0a.c0c8d0a.e0a8e0b.c0c8d0a.b" },
    { 32, 30, 0, 2,
      ".j0c.a0a.z0a8b0b8a0a.x0a3b8b0d.x0c8b0d.x0c8b3c0a.v0c8cEb3aEa0a.u0c8f0d.s0c8g0c.a0b.f0a.i0d8e0e8a0h.h0f8d0c.b0a5bDe0a.f0c8c0k5a0a5b0a5c0a.e0c8m0a3cFa0a"
      "8a0d.d0a8a0a8a0a8l3cFa0a.a0a8a.f0c8a0b8d0d8c0aDa5b0a.b0b.f0b8a0c8e0j.l0d8f0a.b0c.r0b8f0a.w0a8a7a8d0a.x0b8a7d0a.w0c8d7a0a.w0b8f0b.v0b8a0a8e0a.t0c8b0b8d"
      "0b.q0d8a0a8a0c8d0a.p0d8a0a8a0d8d0a.p0c8a0a8a0c.a0b8c0a.p0d8a0b.c0b8b0c.p0b8a0b.d0b8e0a.p0b8a0b.b0b8g0a.p0d.b0b8g0a.m" },
    { 32, 31, 0, 0,
      ".j0c.a0a.z0a8b0b8a0a.x0a3b8b0d.x0c8b0d.x0c8b3c0a.v0c8cEb3aEa0a.u0c8f0d.s0c8g0c.a0b.f0a.i0d8e0e8a0h.h0f8d0c.b0a5bDe0a.f0c8c0k5a0a5b0a5c0a.e0c8m0a3cFa0a"
      "8a0d.d0a8a0a8a0a8l3cFa0a.a0a8a.f0c8a0c8c0d8c0aDa5b0a.b0b.f0b8a0d8d0j.l0f8d0a.b0c.s0b8c7b0a.x0a8a7d8a0a.x0b8b7a8a7a8a0a.w0b8g0a.u0b8c0b8d0a.s0b8c0d8c0a"
      ".r0c8c0d8c0a.p0d8c0d8c0a.p0c8d0d8c0a.q0b8d0b.a0b8b0a.r0b8b0c.b0a8c0a.r0b8b0b.c0a8c0a.s0b8b0a.c0a8b0a.u0a8b0a.d0b.w0b.z" },
    { 24, 31, 0, 0,
      ".h0e.d0b.l0a1a8b0a8a0a.c0a3a0a.j0a1a3a8c0c.b0a3a0a.k0c8e0a.a0a3a0a.l0c8b3c0a.a0a.l0d8b3aEb0c.k0d8g0c.j0c8g0d.j0c8g0d.k0b8f0e.j0c8d0e3a0a.j0b8c0e3c0a.j"
      "0a8e0e3b0a.i0b8l0a.i0b8j0b.j0b8d0f.l0b8e0a.p0b8a7d0a.q0b8c7a0a.q0b8e0a.q0b8e0a.o0e8d0a.n0b8a0d8b0a.n0a8a0a8a0b8c0a.n0a8a0d8b0a.p0d8b0a.q0b8c0a.r0b8d0a"
      ".r0b8d0a.r0b8c0a.t0a8b0a.i" },
    { 24, 27, 0, 0,
      ".f0e.e0c.j0a8c0a8a0a.c0a3c0a.h0a1a3a8c0c.c0a3c0a.h0c8e0a.b0a3c0a.i0c8b3c0a.a0a3c0a.h0c8c3aEb0b8c0a.i0b8h0a8c0a.i0b8g0a8d0a.i0b8f0a8d0a.j0d8h0a.l0e8e0a"
      ".n0c8e0a.o0b8e0a.o0c8d0a.p0b8d7a0a.p0b8c7a0d.n0b8a7b8e0a.m0a8a7a8h0a.l0b8i0a.l0c8b0b8d0a.m0f8c0a.o0c8d0a.p0b8d0a.q0c8c0b.q0b8d0a.r0c8b0a.t0b8a0a.h" },
    { 24, 31, 0, 0,
      ".g0e.r0a8c0a8a0a.p0a1a3a8c0c.p0c8e0a.b0b.l0c8b3c0a.a3b0a.j0c8c3aEb0e.i0c8h0a8a0b.i0c8h0d.i0c8i0c.j0c8f0d.l0c8d0c3b0a.k0c8b0d8a3b0a.k0b8c0a8e0a.l0b8g0b"
      ".l0c8e0b.n0c8c0c.o0d8b7a0b.o0d8a7a8b0a.p0b8a7b8c0a.o0a8a7a8e0a.p0e8c0a.p0e8b0a.r0c8b0a.q0c8c0a.q0c8c0a.q0b8d0a.p0c8c0a.q0c8d0a.q0c8d0a.r0c8b0a.t0a8b0a"
      ".f" },
    { 24, 27, 0, 0,
      ".i0c.a0a.r0a8c0a8a0a.p0a3b8c0c.p0c8e0a.p0c8b3c0a.n0d8b3aEb0c.k0c8h0a8a0a.j0b8i0c.j0b8h0d.k0c8d0f.k0d8e0b8a0a.k0c8h0a.l0b8j0a.k0b8c0c8d0a.k0c8b0g.m0b8b"
      "7b0b.p0b8a7a8f0a.m0c8h0b.l0c8a0c8a0a8c0a.l0e8c0b8a0a.n0b8b0c8b0a.m0b8d0b8a0a.n0b8d0a8a0a8a0a.m0c8d0b8a0a.n0c8c0a.a0a.p0b8c0a.t0c.e" },
    { 24, 26, 0, 0,
      ".i0d.r0c8c.p0c8e.o0a8d3d.n0a3b8a0a8a3aEb3a.o0e8d.s0b8c.r0d8b.r0f.r0aFa3a0b3a0a.d0b.k0a3d8b0d3a7a0a.j0a7a3b0a8g0b.k0f8f0a.j0b8c0d8d0a.k0b8a0g8b0a.l0b8b"
      ".d0c.l0b8c0a.c0c.l0c8c0e8a0a.k0d8c0b8d0a.k0g8e0a.k0f8e0a.l0c8e0b8b0a.k0b8e0b8c0a.l0b8c0c8c0a.m0b8b0a.a0a8b0a.o0c.c0b.d" },
    { 24, 27, 8, 0,
      ".j0d.a0d.o0c8a0b8c0a.n0a8g3a0a.l0b8f0b3a0a.k0a1a3b8b0a8c0a.n0f8c0a.p0b8e0a.p8g0a.j0a.e8g0a.i0a3a0a.d0c8c0a.j0a3a0g8b0b.l0b8i0a.k0b8a0a8a0a8f0a.k0e8a0a"
      "8e0a.l0h8c0a.o0e8b0a.m0f8a7c0a.l0d8g0a.l0b8h0a.l0b8c0f.m0a8b0b8a0c.o0a8a0b8d0b.m0a8a0d8d0a.m0a8a0d8d0a.n0d8d0a.p0b8c0b.r0a8a0b.p" },
    { 24, 27, 0, 0,
      ".k0f.q0a1a3a0a8a0e.o0k.n0c8c0c8a0a.m0b8e0a8c0a.l0b8g0a3a0a.k0b8h0a3a0a.k0b8g0a.a0a.i0b.a0b8g0a.j0a3b0d8d0b.k0a3a0b8i0a.j0a1a0a8j0a.k0b8j0a.j0a3a0b8h0b"
      ".k0a7a0c8e0c.l0c8e7b0a.l0b8a7f8b0b.k0b8k0a.j0c8j0a.k0d.d0b8b0a.l0c.e0a8a0a.l0b8b.e8a0a8a0a.j0c8b.e8c0a.i0c8b0a.f8b0a.j0b8b0a.f8a0a.l0b8b.f0a.n0a.m" },
    { 24, 31, 8, 0,
      ".d0a.f0e.k0a3a0a.d0a8a0b8b0a.j0a3a0a.c0c8c3b0a.i0a3a0a.b0b8d0c.k0b.a0a3c8b0a8a0a.m0cEb3a8e0a.k0a8a0a8j0a.j0c8j0a.j0d8i0a.j0h8d0a.j0a3a0a3a0f8b0b.j0a3c"
      "0d8d0a.k0a3b0b8h0a.j0a3a0a8j0a.k0e8h0a.m0d8f0a.o0c8e0a.p0c8d0a.p0a8a7a8d0a.o0c8a7d0a.n0c8e0a.n0c8f0a.n0b8d0c.o0b8d0b8a0a.o0b8d0a8a0a.p0b8c0a8a0a.p0c8c"
      "0a.p0c8d0a.p0a8e0a.p0b8c0b.q0b8a0b.l" },
    { 24, 28, 8, 0,
      ".d0c.d0a.a0c.k0a3c0a.b0a8a0a8c0a.j0a3b0a.b0c8c3b0a.i0a3b0a.a0b8d0c.j0a3a8b0a3c8b0a8a0a.l0b8bEb3a8e0a.j0c8b0a8h0a.i0a3a0a8b0b8g0a.j0c8b0b8f0a.l0a8c0b8d"
      "0a.m0b8g0a.o0b8f0a.p0b8f0a.p0b8e0a.p0c8e.q0b8e0a.m0d8a7a8d0a.l0f8a7b8b0a.l0b8g7b0a.l0b8i0a.l0c8c0b8c0a.m0b8d0d.o0b8e0a.q0c8c0a.p0c8d0a.p0b8d0a.p0b8c0b"
      ".q0b8a0b.l" },
    { 24, 31, 8, 0,
      ".k0a.a0c.r0a8a0a8c0a.p0c8e0a.n0a8e0c.k0b.a0a3c8b0a8a0a.k0a3b0bEb3a8e0a.j0a3b0a8j0a.i0a3b0b8i0a.i0b8a0b8i0a.i0b8b0c8f0a.j0c8b0d8c0a.k0a3a0a8b0b8e0a.l0c"
      "8i0a.l0c8h0a.m0e8e0a.p0d8c0a.o0b8a7b8c0a.o0c8b7c0a.n0c8e0a.n0c8f0a.n0b8e0b.n0c8d0a.p0b8d0a.q0b8d0a.r0a8d0a.r0b8c0a.r0b8d0a.p0c8d0a.o0c8d0a.p0b8c0b.q0e"
      ".o" },
    { 24, 37, 8, -7,
      ".z.l0d.t0a5bDa0a.s0a5bDa0a.s0a5bDa0a.s0a5bDa0a.r0c5aDa0a.r3a8a0bDa0a.p0d8a0c.k0f8e0a.k0a8a0a8j0a.j0c8bEa3a8c0a8b0a.j0b8d3a8b0a8c0a.j0b8f0a3a8b0b.k0b8e"
      "0a3b0a8a0a.k0d8d0b8a0a.i0b.b0c8g0a.h0a3b0b.a0c8e0a.i0a3b0e8d0b.k0c8i0a.k0b8j0a.l0b8h0a.n0c8f0a.o0d8b0b.o0e8a0b.o0d8a7c.p0b8e0a.o0b8d0b.p0b8b0c.q0c8c0a"
      ".r0c8c0a.r0b8d0a.r0b8d0a.p0c8d0a.p0b8d0a.p0b8c0b.q0b8b0a.o" },
    { 24, 37, 0, -7,
      ".z.z.a0d.t0a5bDa0a.s0a5bDa0a.s0a5bDa0a.s0a5bDa0a.d0a.n0a5bDa0f.n0a5aDa3aFa0d8a.n0a5a3bDa0a8c0a.n0a5a3bDa8e.o0a3b0a8bEb3aEa.n0d8b3c8a.n0b8a0b8d0b.m0b8b"
      "0b8b0b8a.m0b8b0g.b0a.k0a8b0f.b0a3a0a.j0a8b0b8c.c0aFa0a.j0b8b0a8b0a.c0a3a0a.j0b8f.d0a.k0c8e.q0c8d.q0c8b7b.r0a8a7b8a7a0a.q0b8e0a.p0c8e0a.p0d8c0a.q0d8c0a"
      ".r0b8c0a.r0b8c0a.r0b8c0a.q0c8b0a.q0c8c0a.q0c8c0a.r0b8d0a.r0b8d0a.r0b8c0a.d" },
    { 24, 32, 0, 3,
      ".e0b.a0d.a0c.k0f8c0c8a.c0a.f0a3a8b0b8d0a8c.b0a3a0a.e0a3a0a8j0a.b0aFa0a.f0a.a0a8b3e8a0a.c0a3a0a.h0a8bEa3bEa3a8a0a.d0a.i0b8g0a.n0b8h0a.m0c8d0b8a0a.n0d8b"
      "0d.n0j.n0b8a0e8b.m0c8h.m0b8c0a8e.m0b8b0c8c7a0a.l0b8b0c8b7b0b.k0b8b0b8a7b8c0b.j0b8b0a.a0c8d0a.j0b8b0a.b0c8d0a.i0c8b0a.b0c8c0a.j0b8b0a.c0b8c0a.j0b3b0a.b"
      "0c8b0a.l3c0a.a0c8c0a.k0a3a5b3a0c8c0a.l0a3a5bDa0c8d0a.l0a5bDa0d8d0a.k0a5bDa0a.a0b8d0a.k0a5bDa0a.c0a8c0a.k0a5bDa0a.d0b8a0a.k0a5bDa0a.s0d.z.k" },
    { 24, 30, 8, 4,
      ".d0a.e0e.l0a3a0a.c0a3b8b0d.a0c.e0a3b0a.c0b8c0a8b0a8c0a.d0a3b0a.e0a8i0a.e0a3a0a.b8a0d8f0a3a0a.e0a8b0e8h0b.g0a8b0c8i0a.h0b8b0a8a0a8g0a.j0b8a0b8h0a.k0a8b"
      "0b8f0a.l0b8b0b8d0a.n0a8g0b.n0b8g0a.n0b8g0a.m0c8c0a8c0a.k0c8a7a8c0a8c0a.j0e8a7b0b8b0a.j0d8e0b8b0a.j0c8c0c.a0a8b0a.k0b8b0c.a0a8a0c.k0c8c0a.a0a3c0a.l0c8c"
      "0b3a5a3a0a.m0b8d0a3a5a3a0a.l0b8d0a5bDa0a.l0c8d0a5bDa0a.l0b8c0c5bDa0a.k0b8c0a.b0a5bDa0a.k0b8a0b.c0a5bDa0a.l0b.e0d.z.g" },
    { 32, 29, -8, 1,
      ".z.a8a0a.w0a.f3b0a.u0b.f0b.u0a3b.f0a.u0aEa3aEa.f8a0a.r0d8b.f8b0a.g0a.f0b.a0c8c.f8b0a.g0h8a0e8b.f8b0a.g0aDe5b0a.b0e.f8a0a.h0a5c0a5b0a5a0h3a8c0c.h0d8a0a"
      "Fa3c0b8a0a8a0b8g0a.j8a0a.a0aFa3c0b8a0a8a0b8g0a.i0b.b0a5bDa0b8c0e8d0a.n0h.c0c8c0a.r0c.e0a8a7a8c0a.x0d7c0a.w0d8d0a.v0c8f0a.v0b8f0a.v0b8e0b.w0b8d0a.y0b8c"
      "0b.z0b8d0a.y0c8d0a.z0c8c0a.y0b8d0a.x0b8d0a.x0b8d0a.y0b8a0c.d" },
    { 32, 31, 0, 0,
      ".h0c.a0a.z0a8b0b8a0a.x0a3b8b0d.x0c8b0d.x0c8b3c0a.v0c8cEb3aEa0a.u0c8f0d.s0c8g0c.c0b.f0a.g0d8e0d.b0a8a0h.h0c8e0c.d0a5bDe0a.g0e8b0i5a0a5b0a5c0a.f0d8i0c3c"
      "Fa0a8a0d.f0c8k0a3cFa0a.a0a8a.h0c8l0aDa5b0a.b0b.h0b8e0l.m0b8c0d.c0c.q0b8d0a.y0b8b7b0a.y0a8a7b8b0b.x0b8e0a.y0b8e0a.y0c8c0a.y0c8c0a.x0c8d0a.w0c8d0a.w0c8d"
      "0a.x0c8c0a.z0c8c0a.z0c8b0a.z.a0b8c0a.z.b0a8b0a.s" },
    { 24, 32, 0, 0,
      ".g0c.a0e.m0h8c0e.g0a1a3a0a8b0a8f0a8b0b.f0e8j0a3b0a.i0a8j0c.j0b8h0a.m0b8h0a.n0b8g0a.n0b8f0b.n0c8e0a.p0c8c0b.p0c8c0b.p0b8e0b.n0c8f0a.n0c8f0b.m0b8h0a.m0b"
      "8e0a8b0b.l0b8e0a8c0a.l0b8e0b8b0a.l0b8b7c0b8b0a.l0a8a7b8d0a3b0a.l0c8e0c.m0c8f0a.n0b8g0a.n0b8c0a8c0a.n0b8c0b8b0a.o0b8c0b8a0a.o0b8c0b8a0a.o0b8c0a.q0b8e0a"
      ".p0a8f0a.p0a8b.l" },
    { 24, 32, 0, 0,
      ".k0e.a0c.k0e8d0b8a3a0a.h0b8b0a8i3b0a.f0a1a3a8k0c.g0e8h0b.m0a8i0a.m0b8h0a.m0b8h0a.n0b8g0a.n0b8f0b.o0b8d0b.p0b8d0b.o0b8f0b.n0b8g0a.m0b8h0a.m0b8h0a.l0b8b"
      "0a8e0b.l0b8b0b8e0a.l0b8b0b8e0a.l0a8b0c8e0a.l0a3b0a8a7c8c0a.m0d8c7c0a.n0c8f0a.n0b8g0a.n0b8b0a8d0a.n0a8c0a8d0a.n0a8c0a8c0a.o0a8b0b8c0a.r0b8c0a.q0b8e0a.p"
      "0b8e0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".g0c.a0e.m0h8a0a8a0e.g0a1a3a0a8b0a8f0a8b0b.f0f8a0a8g0a3b0a.i0a8a0a8h0c.j0b8a0a8f0a.m0c8g0a.n0c8f0a.n0b8a0a8d0b.n0c8a0a8c0a.p0c8c0b.p0c8c0b.p0b8e0b.n0d"
      "8e0a.n0c8f0b.m0b8a0a8c0a8b0a.m0c8d0b8a0b.l0b8e0a8a0a8a0a.l0c8d0b8b0a.l0b8b7c0c8a0a.l0a8a7b8d0a3b0a.l0d8d0c.m0c8f0a.n0b8a0a8b0a8b0a.n0c8b0a8a0a8a0a.n0b"
      "8a0a8a0b8a0b.o0b8c0b8a0a.o0c8b0b8a0a.o0b8c0a.q0b8a0a8c0a.p0a8a0a8d0a.p0b8a.l" },
    { 24, 32, 0, 0,
      ".k0e.a0c.k0e8a0a8a0c8a3a0a.h0b8a0c8a0a8a0a8a0a8b3b0a.f0a1a3a8b0a8a0a8f0c.g0e8a0a8a0a8d0b.m0b8a0a8f0a.m0c8g0a.m0b8a0a8e0b.n0b8a0a8e0a.n0c8a0a8a0a8a0b.o"
      "0c8c0b.p0b8a0a8a0c.o0b8a0a8c0c.n0c8e0b.m0c8a0a8c0a8a0a.m0b8a0a8e0b.l0b8a0c8c0c.l0c8a0c8c0b.l0b8a0c8c0a8a0a.l0a8a0e8c0b.l0a3b0b8a7b8a0a8a0a.m0d8a0a8a7c"
      "0a.n0d8a0a8c0a.n0c8a0a8a0a8b0a.n0b8a0c8c0a.n0a8a0a8a0a8a0a8b0a.n0b8b0b8b0a.o0a8a0c8a0a8a0a.r0c8b0a.q0c8a0a8b0a.p0b8a0a8a0a8a0a.q0d8b0a.e" },
    { 24, 32, 0, 0,
      ".g0c.a0e.m0i8a0f.g0a1a3a0b8a0c8a0a8a0b8b0b.f0f8a0a8a0a8a0a8a0a8a0a1a3a0a.i0c8a0a8a0a8a0a8b0c.j0d8a0a8a0a8a0b.m0c8a0a8c0a8a0a.n0c8a0a8a0a8a0b.n0d8a0a8a"
      "0c.n0e8a0a8a0a.p0e8a0b.p0d8a0c.p0c8a0a8a0c.n0e8a0a8a0b.n0d8a0a8a0a8a0b.m0c8a0a8a0c8a0a.m0d8a0a8a0e.l0c8a0a8a0c8a0b.l0d8a0a8a0c8a0a.l0c8a0a7b0e.l0a8a0a"
      "7a8a0a8a0b1a3a0a.l0e8a0a8a0c.m0d8a0a8a0a8a0a.n0c8a0c8a0b.n0d8a0c8a0a.n0c8a0f.o0c8a0c8a0a.o0d8a0d.o0c8a0b.q0c8a0a8b0a.p0b8a0a8a0a8a0a.p0c.l" },
    { 16, 37, 0, 0,
      ".f0b.nFa3a0a.m8a3b0a.j0c3b0a.jFa3a0d.j8a3b0a8b0c.a0a.e0a3b0aEa8c0b8a0a.d0a3a8a0a3a8e0a3a.d0a8b0a8a0a8d0b.d0a8b0b1a8b0a8a0a.e0a8b0b3b0b8a0a.e0a8b0a8a0c"
      "8a0b.e0a8b0a8e0a.f0b8a0b8c0a.g0b8b0a8a0b.i0a8e0a.i0a8e0b.h0b8d0b.h0b8e0a.h0b8e0a.i0b8d0a.i0b8b7b0b.h0a8a7b8c0a.h0b8e0a.h0b8c0a8a0b.g0b8c0a8c0a.f0b8c0b"
      "8b0a.f0c8b0b8b0a.g0b8c0a8a0a.h0b8d0a.j0b8c0a.k0b8b0b.j0b8c0a.j0a8c0a.j0b8b0a.j0b8b0a.k0b8a0a.e" },
    { 16, 37, 0, 0,
      ".l0d.k0a3bFa0a.k0a3aFa0a.j0d8a.i0b8a0a3b0a.d0e8b0a3bFa0a.c0a8a0b8cEa0a3a0b.c0a3a0b8d3a0a8a0a.d0c8d0a8c0a.f0a8a0a8b3a0b8b0a.e0a8a0b1a3a0b8b0a.e0b8a0c8a"
      "0a8b0a.f0b8c0b8b0a.g0c8a0a8c0a.h0d8c0a.h0c8d0a.h0b8d0b.h0b8d0b.h0a8e0b.h0a8e0a.i0b8b7b8a0a.h0a8a7b8b7a0a.f0d8d7a0a.e0e8e0a.d0c8a0c8d0a.c0b8c0c8d0a.c0a"
      "8c0d8c0a.d0a8c0d8c0a.d0a8b0a.a0b8c0a.f0a8a0a.a0b8c0a.g0a.a0b8c0a.i0c8b0b.i0b8c0b.j0a8d0a.k0a8d0a.k0b8b0a.l0c.f" },
    { 24, 18, 0, 0,
      ".a0e.c0b.m0aFa3d0c1a3a0a.l0a3d0f8a0b.k0bFa0d8f0a.l0bFa3a0a8aEa3a8d0a.l0a8a3b8b3a8c3a0a.m0a3b0a8d0a3a0b.l0a3b0b8d0b8a0a.k0b8b0c8a0b8b0a.l0b8a0e8c0a.l0b"
      "8e0a8a0f.i0b8d0b8a0b8d0a.i0b8a0c8h0a.j0d8i0a.k0c8g0c.l0c8c0dFa0a.m0f.c0a.o0c.i" },
    { 24, 16, 0, 0,
      ".g0j.l0b8a0a8a0a8f0a.j0f8h0a.h0b8c0f8d0a.g0a1a3a8e0e8c0a.h0a1a0b8d0a8a0d8a0a.h0c8f0b.c0a.h0a8aEa3a8f0a8a0a.j0a8a0a8cEa3a0a8a3a0a8a0b.h0a3a0b8f0a3a0a8c"
      "0a.g0aFa3a0c8c0c8e0a.g0e8a0c8c0a8c0a.j0e8c0b8c0a.k7a3c8b0c8c0a.k0bFa3b0b.a0b8b0a.m0d.c0a8a0a.g" },
    { 24, 21, 0, 3,
      ".k0d.a0b.p0a1a3a8b0d.p0c8e0b.p0b8f0a.n0aEa3a8c3a8c0a.j0d8c3aEa3a8b3b0a.g0c8a0b8g0b3a0a.f0b8c0c8e0a.b0a.f0b8a0a8b0a8a0a8c0c.h0a3a8a0a8a0i8a0a.h0a3bFa0g"
      "8a0a8c0a.g0aFa3a0a.a0b8a0b8a0a8d0a.h0b.c0b8b0a8a0a8c0a.m0a8c0c8c0a.n0c.b0a8c0a.s0b8b0a.s0b8b0a.s0a3a0c.r0aFa3c0a.s0a3aFa3a0a.t0c.d" },
    { 16, 27, 0, 5,
      ".s0b.a0e.a0c.c0a8a0c8c0b8b1a0a.a0a1a8b0a8f0b3a0a.a0a3a0a8a3c8a3c8a0b.b0c8a3aEb3aEb3a8a0a.e0a8i0a.e0b8h0a.f0b8b0c8a0a.g0c8a0c8a0a.e0c8a0g.d0g8a0a8a0b.c"
      "0c8d0d8b0a.b0b8c0b8g0a.a0b8b0b8d0b8b0a.a0b8b0d7a8a0c8b0a.a0a7a3bFa0e.a0a8b0a.a0a3aFa3a0a8a0a8b0bFa3b0a.b0d8a0a8b0a.a0a3b0a.b0b8d0a8b0a.a0a7a0a.b0b8c0b"
      "8b0a.b0a.c0b8c0d.g0b8c0a.j0c8b0a.i0a8e0a.i0a8d0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0h8c3c0a.h0b8a0a8a3a0a8d3cFa0a.f0c8d3b0d7a0c.f0b8e0d.c0a.h0a3b8f0b.n0d8a3a8d0a.n0b8b3aEa8d0a.m0b8f0a8a0a.n0c8d0c.o0dFa0a7a0a.m0a.a0c8b3c.m0e8a0a"
      "8b3a0a.l0b8a0f8a0a.m0a8c0c8a0c.n0a8c0a8a0a8b0a.p0b8d0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0c8b0d.o0e8c0b.m0c8b0b8d0a.k0b8d3b0e.j0b8d0a8a0a8c0a.j0b8f0a8b0a8b0a.i0a8f3aEa8a0b3b0a.h0b3b0a3aEa8c0c3b0a.g0c1a0b8f0aFa0a7a0a.f0h8b0b8a0c.a0a.f"
      "0b8a0b8b0f.k0a8b0a8c0e.l0a8e0a8b3b0a.m0a8b0a8b0a7a0b.o8a0d.a0a.j" },
    { 24, 21, 0, 3,
      ".f0b.a0d.p0e8a3b0a.m0c8b0a8b0b.m0b8f0b.m0c8e3aEa0a.l0a1a3a8a0a3aEb8c0d.i0a1a0c8g0b8a0b.h0a.b0b8e0b8c0b.k0c8b0a8a0b8d0a.i0k8c3a0a.g0c8d7a0a8a0cFa3b0a.g"
      "0b8e0b8a0b.a0a3aFa0a.g0b8b0a8a0b8b0a.c0b.h0a8c0c8a0a8a0a.m0b8b0a.b0c.n0a8c0a.s0a8b0b.t0b3a0a.s0a3cFa0a.r0a3aFa3a0a.t0c.q" },
    { 16, 27, 0, 5,
      ".b0c.a0e.a0b.c0a1a8b0b8c0c8a0a.b0a3a0b8f0a8b1a0a.b0b8a3c8a3c8a0a3a0a.c0a8a3aEb3aEb3a8a0c.c0a8i0a.e0a8h0b.f0a8a0c8b0b.g0a8a0c8a0c.h0f8a0b.f0b8a0a8a0f.d"
      "0g8a0a8b0a.c0b8a0a8i0a.a0b8c0a8c0b8c0a.a0a8c0b8b7b0b8b0c8b0c7a0e8b0b8b0a.a0d8aFa3b7a0a.a0a3bFa0e8a0a3aFa3a0a.a0a3b0a.a0b8a0a8b0c.b0a7a0a.a0b8f0b.c0a.b"
      "0b8b0b8c0a.g0e8c0a.j0b8c0a.j0a8b0c.j0b8d0a.j0b8c0a.k0d.b" },
    { 24, 29, 0, 3,
      ".h0c.a0b.a0b.n0a3a8b0a8b0a8a3a0a.m0c8e0b.p0b8b3c0a.o0c8b3aEb3a0a.a0b.k0b8h0a7a0a.k0b8h0d.k0b8g0bFa0a.j0d8b0h.j0c8b0b8d0b.k0b8g0b7a0a.k0b8b0a8b0b.a0a7a"
      "0a.k0a8c0d.b0a7a0a.k0a8f0a.b0a7a0a.k0b8d7a0a.b0a7a0a.k0b8b7c0b.a0a7a0a.l0b7a8b7a8b0b7a0a.l0c8a0a8d0a7a0a.m0d8d0a7a0a.n0d8c0a7a0a.p0b8c0a7a0a.p0b8c0a7a"
      "0a.p0b8c0a7a0a.p0b8f0a.p0b8e0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".j0c.r0c8c0c.n0a3a8f0a3a0a.n0c8b3c0a.o0c8b3aEb3a0a.b0b.j0b8h0b7a0a.j0b8h0e.j0b8g0cFa0a.k0b8c0c8a0d.j0d8g0b.k0c8f0b7a0a.k0b8e0b.a0a7a0a.l0a8d0b.b0a7a0a"
      ".l0b8c7a0d7a0a.l0b8a7b0a8c0a7a0a.m0b8a0a8e0b.m0b8g0b.n0b8b0b8b0b.n0f8b7a0a.o0d8c7a0a.p0b8d7a0a.p0b8f0a.p0b8e0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".g0b.a0b.a0c.n0a3a8a0b8a0a8b3a0a.n0c8d0c.n0a3c8b0b.l0b.a0a3aEb3a8d0a.k0a7a0c8g0a.j0e8h0a.j0aFa0b8h0a.k0h8d0b.k0b8d0b8d0a.k0a7a0b8h0a.k0a7a0a.a0b8b0a8c"
      "0a.k0a7a0a.b0d8c0a.k0a7a0a.b0b8e0a.k0a7a0a.b0a7a8e0a.k0a7a0a.a0b8a7b8c0a.k0a7a0d7a8b7b0a.l0a7a0c8f0a.l0a7a0b8c0a8b0a.m0a7a0b8c0c.n0a7a0a8d0a.p0a7a0a8d"
      "0a.p0a7a0b8c0a.o0d8d0a.o0b8e0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".k0c.r0d8b0c.n0a3a0b8e3a0a.n0a3c8b0c.j0b.b0a3aEb3a8d0a.j0a7a0d8g0a.i0e8i0a.i0aFa0d8g0a.j0d8a0c8d0a.l0b8i0b.k0a7a0b8h0a.k0a7a0a.a0b8f0a.k0a7a0a.b0b8d0a"
      ".l0a7a0d7a8d0a.l0a7a0e7b8b0a.l0c8c0b8a7a0a.m0b8h0a.m0b8b0a8d0a.n0a7a8c0a8c0a.n0a7a0a8c0c.o0a7a0b8c0a.o0d8d0a.o0b8e0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".n0e.r0a8b3a0a3a0a.o0b8c3b0a.o0a8d0c.p0a3a8b0a8c0a.l0cEa3a8g0a.j0c8j0a.b0a.g0c8j0a.a0aFa0a.f0c8j0c3b.g0c8h0a8c3b.h0d8a0a8c0a8c0a3b.a0h8k0a.a0cFa3b1a0a"
      "8l0b.e0a3c0a8k0b.f0aFa3a0f8g0b.g0b.e0c8d0b.o0c8d0b.o0b8c7b0a.p0a8a7c8b0a.o0c8e0a.n0d8f0a.l0d8d0b8a0a.l0b8e0a8c0a.k0c8d0c8b0b.j0b8c0g8b0b.g0b8c0b.d0c8c"
      "0a.e0d8b0b.c0d8d0a.c0c8e0a.b0c8f0a.b0c8f0a.b0c8d0b.c0c8f0a.m" },
    { 24, 30, 0, 2,
      ".g0e.r0a8a0a8b3a0a.p0c8c3b0a.n0a8e0c.n0a3c8b0a8a0a.m0cEb3a8e0a.k0a8a0a8j0a.j0d8i0a.j0e8h0a.k0d8g0a.m0d8f0a.o0c8b0a8c0a.p0b8a0b8b0a.q0d8c0a.l0g8d0a.k0a"
      "Fa3b0a8f0b.l0a3c0a8c0d.l0aFa0g7c0a.l0a.c0b7b8c0a.o0c8f0a.m0c8e0a8a0a.m0b8e0b8a0a.l0c8c0c8c0a.k0c8c0c8b0a8a0a.j0b8c0a.a0c8d0a.h0c8c0a.c0b8d0a.f0c8d0a.b"
      "0d8d0a.d0e8c0a.a0c8f0a.c0c8f0a.a0b8e0b.d0b8g0a.m" },
    { 32, 28, -8, 4,
      ".l0f.y0a8b0a8b3a0a.x0a8a0a8c3b0a.v0a8e0c.v0a3d8a0a8a0a.u0bEa3aEb3a8d0a.s0c8j0a.r0a8a0b8i0a.r0e8h0a.s0d8g0a.o0k8f0c.k0a3b0a8q0a.i0a3c0c8p0a.h0aFa3a8a7a"
      "0h8d0c8d0a.h0d.g0c8d0b8c0a.u0b8c0c8b0a.v0b8c0a3b8a0a.v0a8a7c0a7a3b0a.u0c8d0bFa0a.t0c8f0b.t0c8e0a8a0a8a0b.r0c8c0b8f0b.p0b8d0d8f0a.o0b8d0a.a0e8c0a.o0b8d"
      "0a.c0b8d0a.m0e8b0a.c0b8d0a.m0c8f0a.b0b8c0a.n0b8g0a.m" },
    { 24, 30, 0, 2,
      ".f0c.a0b.q0a1a3a8a0a1a8a0a.o0a1a3a8b3a0a8a0b.o0c8b0a8c0a.o0c8b3d0a.n0b8c3aEb3aEa0a.h0b.b0b8h0a8a0a.f0a3aFa0a.a0b8g0d.f0a3b0a.a0b8g0d.f0a3bFa0a.a0b8e0e"
      ".f0a8a0g8c0e.g0b8d0d8d0h.c0b8r3a0a.c0c8p3b0a.d0e8g0e3b0a.g0c8e0a.e0aFa0a.h0b8e0a.f0a.i0c8d0a.p0c8b7b0a.p0b8a7b8c0a.n0d8f0a.m0e8f0a.l0g8d0a.i0f8b0c8d0a"
      ".g0f8b0a.a0c8c0b.f0b8e0a.c0b8d0a.f0b8d0a.d0b8d0a.g0b8d0a.b0c8c0c.g0b8c0a.b0b8g0a.n0b8g0a.a" },
    { 24, 30, 0, 2,
      ".k0c.a0a.r0a1a8b0a8a0a.p0a1a3a8c0c.p0c8e0a.p0c8b3c0a.n0c8c3aEb0c.k0c8h0a8a0a.j0b8b0c8c0d.j0b8a0a3cFa0a8a0d.k0b8a3bFa0f.k0c8b3a0f.l0b8b0f.m0c8b0a8b0a.o"
      "0b8c0a8b0b.n0b8c0a8a0a3b0a.m0b8b0a8b0a3b0a.n0a8a0b8c0aFa0a.n0b7b8c0b.o0b8b7c0a.o0b8f0a.n0d8f0a.m0b8a0b8f0a.k0b8c0c8d0a.h0d8e0c8c0a.g0c8e0b.a0b8c0a.g0b"
      "8c0d.b0b8d0a.f0b8c0b.d0b8d0a.g0a8d0b.b0c8c0c.g0a8d0a.b0b8f0b.n0b8g0a.b" },
    { 32, 27, 0, 5,
      ".o0c.z.a0b1a8b0a.y0b1a3a8c0b.x0d8d0a.w0e8b3a0a.v0d8d3aEa0c.s0b8j0b.r0b8j0b.r0c8d0b8d0a.o0f8f0d.n0c8b0b8i0c.l0b8c0c8l0f.f0b8b0c8f0b8g3cFa.g0f8e0g8c3c0a"
      ".j0c8d0b.e0e3aFa0a.j0b8a7d0a.k0b.j0d8d0a.w0d8e0a.u0b8a0d8d0a.q0d8c0c8e0a.n0e8e0c8d0a.m0d8c0a8b0a.a0b8d0a.m0b8d0a.a0b.b0b8c0a.n0a8d0b.d0c8c0a.o0a8d0b.b"
      "0c8c0c.o0a8c0b.b0b8g0a.v0b8g0a.j" },
    { 24, 32, 0, 0,
      ".m0a.a0c.r0a8a0a8b3a0a.p0c8c3b0c.l0b8d0d3b0a.j0a3c8b0a8a0a.a0a3b0a.h0cEb3a8e0a.a3a8a0a.g0a8a0a8j0a8b0a.g0d8i0a8b0a.g0d8i0a8a0a.i0d8g0a8b0a.j0f8f0a.m0b"
      "8f0b.n0b8b0a8c0a.n0b8b0b8b0a.n0f8c0a.m0a3c0b8c0b.l0aFa3c0a8d0a.n0bFa0c8b0b.n0b8b0e8a0a.l0c8i0a.k0b8d0b8d0a.k0b8c0c8e0a.j0c8b0a.a0b8d0a.j0c8b0a.a0b8d0b"
      ".j0b8c0a.a0b8e0a.i0c8c0a.a0b8e0a.i0b8c0a.a0c8d0a.h0b8d0a.b0c8c0a.h0b8b0b.c0b8d0a.h0e.d0a8d0a.j0b.f0a8b0b.t0b.e" },
    { 24, 31, 0, 1,
      ".j0a.a0c.r0a8a0b8a3a0a.p0d8b3b0a.n0b8d0c.n0a3c8b0a8a0a.m0cEb3a8e0a.k0a8a0a8j0a.j0d8i0a.j0d8i0a.k0d8g0b.l0e8g0c.f0g8k0b.c0b8a0a8c0b8k3a0a.a0a3c0f8e0d8a"
      "3c0b3b0a.e0b8e0b.a0a3bFa0b7a0a.f0b8f0a.a0aFa0b.b0b.f0b8c7c0a.b0a.l0a8a7c8c0a.o0b8a7a8a7a8c0a.m0c8a7a8f0a.l0b8i0a.k0c8c0b8e0c.h0b8c0a.a0b8g0a.g0b8c0a.b"
      "0c8e0a.g0b8c0a.c0d8c0a.h0b8c0a.d0b8c0a.h0c8b0a.d0b8c0a.h0c8b0a.d0c8a0a.i0b8c0a.e0c.j0b8b0a.s0d.l" },
    { 24, 32, 0, 0,
      ".f0c.a0a.r0a1a8b0a8a0a.l0c.a0a1a3a8c0c.k3c0a.a0c8e0a.j3d0a.a0c8b3c0a.i3aFa0a7a0c8d3aEb0c.g0g8h0a8a0a.f0b8a0c8h0h.b0b8a0d8g0d8b3b0a.a0b8b0d8e0d8c3c0a.a"
      "0b8c0c8c0hFa8aFa0a.a0c8j0b.d0c.c0c8j0a.k0d8h0a.m0d8f0a.o0b8f0a.o0b8c7c0a.o0a8a7e8b0a.m0c8c7a8a7a8b0a.l0c8c7a8d0a.l0b8j0a.j0c8d0b8d0a.j0c8c0d8c0a.i0c8c"
      "0b.a0b8c0a.h0b8d0b.a0b8c0a.h0b8d0b.a0b8d0a.h0b8b0c.b0b8b0b.i0b8c0b.b0b8c0b.h0b8d0a.c0b8c0a.i0b8c0a.d0b8b0a.j0b8a0a.g0b.l0b.q" },
    { 32, 30, 0, 2,
      ".l0c.a0a.z0a1a8b0a8a0a.x0a1a3b8b0c.x0c8e0a.x0c8b3c0a.v0c8c3aEb0c.s0d8g0a8a0a.r0c8g0d.p0f8f0d.o0c8a0c8e0d.o0c8a0c8d0m.i0e8n3cFa0a.i0d8a0b8k3c0a.k0b8c0e"
      "8e0c3bFa0a.i0b8a7e0a.a0f.c0c.i0d8a7a8a7a8b0a.s0d8f7a8b0a.p0d8f0a8e0a.n0c8f0e8c0a.m0c8e0b.c0c8c0a.l0b8d0b.f0c8b0a.l0b8b0c.h0b8c0a.k0b8c0a.j0b8b0a.l0a8c"
      "0a.i0c8b0a.l0b8b0a.i0b8b0b.m0a8a0a.j0a8c0b.n0a.k0b8d0a.z0b8c0a.z.a0b8b0a.z.c0b.j" },
    { 24, 34, 0, 0,
      ".f0d.a0e.a0c.i0a3aFa0a8a0b8c0c8b0a.h0a3a0a8h0a8c1a0a.g0a3aFa0b3c8a3c8a0b3a0a.g0a3b0a8a3aEb3aEb3a8a0a.a0a.h0d8i0a.j0a8a0b8h0a.k0a8b0b8g0a.k0b8a0b8a0c8b"
      "0a.m0a8b0a8a0c8a0b.m0b8b0f8a0a.m0a8b0a8a0a8a0b8a0b.l0b8b0d8c0a.m0a8i0b.l0a8g0a8c0a.k0b8e0b8d0a.j0b8e0d8c0a.i0b8e0b.a0a8c0a.i0a8a7f0a.a0a7a3c0a.h0b8b7b"
      "8b0a.b0b3b0a.h0b8b7a8a7a8b0a.b0a7aFa0a.h0b8h0a.b0b.h0b8d0b8d0a.k0b8c0a.a0b8c0a.k0b8c0a.b0b8c0a.j0b8c0a.b0b8c0a.j0b8c0a.b0b8c0a.j0b8c0a.b0b8b0b.j0b8c0a"
      ".b0b8c0b.i0c8b0a.b0c8d0a.g0c8c0a.c0c8c0a.g0b8c0b.f0c.h0b8b0b.s0d.m" },
    { 32, 29, 0, 2,
      ".j0c.a0e.a0c.r0a8c0b8c0c8b0a.p0a1a8b0a8f0a8c1a0a.o0a3a0a8b3c8a3c8a0b3a0a.p0a.a0a8a3aEb3aEb3a8a0a.a0a.s0a8i0a.u0a8h0b.v0a8g0g.q0a8a0c8b0a8a0b8a3c0a.p0a"
      "8a0c8a0b8d0a3c0a.n0i8b0dFa0aFa0a.l0d8a0a8a0b8a0c.c0a.a0a.m0c8a0d8a0b.u0b8f0c.u0b8c0d8a0a.u0b8b0b7d0b.t0b8b0a8a7a8a7a8b0b.t0b8a0a8g0a.t0d8a0b8d0b.r0b8a"
      "3b0d8d0a.r0c3b7a0d8c0b.q0cFa0c.b0b8c0a.q0a8b0b.e0a8c0b.o0b8c0a.e0b8a0c.o0c8b0a.e0b8d0a.m0c8c0a.e0c8d0a.l0b8c0b.f0c8c0a.l0c8a0b.j0c.n0c.t" },
    { 24, 32, 8, 0,
      ".m0a.a0c.r0a8a0a8b3a0a.p0c8c3b0d.k0c8c0dFa3a0b.i0b3b8b0a8a0a.a0a3c0a.g0cEb3a8d0c3c0a.f0a8a0a8i0c8a0a.g0d8h0b8b0a.d0a.b0d8g0c8b0a.c0aFa0b.a0c8g0b8b0a.d"
      "0a3c0a.a0f8f0a.e0a3bFa0g8f0a.f0a3a7a0a8c0c8g0a.g0b8l0b.i0c8i0a.l0d8f0a.o0e8b0b.n0i.n0c8c0c.n0c8f0a.n0c8d0b.n0c8d0a.p0c8c0a.r0b8c0a.r0b8c0a.r0c8b0a.r0c"
      "8c0a.p0c8d0a.o0c8d0a.p0c8b0b.r0d.z.o" },
    { 24, 31, 0, 1,
      ".s0a.w8a0a.o0a.f3b0a.m0b.f0b.m0b3a.f0a.l0c8aEa.f8a0a.j0a8a0a8c.f8b0a.i0c8c.f8b0a.i0d8b.f8b0a.j0d8a.a0d.a8a0a.e0l3a8c0c.d0aFa3b0b8d0d8f0a.c0a8a3c0b8d0e"
      "8e0a.c0aFa3a0g.c0c8d0a.d0b.a0b.h0d8b0a.q0g.p0b7a0e.p0b8c7b0a.o0c8e0a.o0b8f0a.n0b8e0b.o0b8d0a.q0b8c0b.r0b8d0a.r0b8d0a.r0c8c0a.q0c8c0a.p0c8c0a.p0c8c0a.q"
      "0f.s0c.f" },
    { 32, 32, -8, 0,
      ".o0c.a0a.z0a1a8b0a8a0a.x0a1a3a8c0c.x0c8e0a.q0b.e0c8a3d0a.c0a.k0a3aFa0a.c0c8b3aEb3aEa0c3a0a.j0a3b0a.b0c8i0b3a0a.j0a3aFa0a.b0c8g0b8a0a3a0a.j0a3b0a.b0c8g"
      "0e.l0a8a0b.b0c8e0d.n0c8a0a.b0c8a0f.p0b8b0e8d0b.r0c8c0c8d0a.s0c8i0b.s0e8g0a.u0d8f0a.w0c8d7b0a.w0a8a7e8a0a.w0c8c7a8a0a.x0c8e0a.x0d8c0a.z0b8d0a.z0b8c0a.z"
      "0b8c0a.y0c8c0a.x0c8c0a.x0c8c0a.y0c8d0a.y0c8d0a.z0c8b0a.z.b0b8a0a.z.d0a.e" },
    { 32, 32, 8, 0,
      ".h0c.a0a.z0a1a8b0a3a0a.x0a1a3b8b0c.x0c8e0a.x0c8b3c0a.v0b8d3aEb0c.s0b8i0a8a0a.r0b8h0d.r0c8g0d.s0c8d0e.t0d8h0g.l0c8m3cFa0a.k0b8n3bFa0a.k0c8b0a8d0j.l0b8d"
      "0d.v0b8e0a.x0b8d0a.y0b8d0a.y0a8a7d0a.y0c8d0a.y0b8e0a.x0d8c0a.y0c8c0a.x0c8d0a.w0c8d0a.w0c8d0a.x0c8c0a.z0c8c0a.z0c8b0a.z.a0c8b0a.z.b0b8a0a.z.d0a.t" },
    { 24, 32, 0, 0,
      ".m0c.m0c.a0e8a3a.k0b3b0c8d0a3a.j0a3b0a3a0a8a3e0a.j0a3bFa0b8b3aEb3aEa8a0a.c0a.e0a3aFa0b.a0a8g0a.b0a3a0a.e0d.a0a8h0a.a0aFa0a.e0a8b0a.a0b8e0e3a0a.e0a8c0c"
      "8d0c8a0a.a0a.g0a8b0c8d0d.j0b8c0b8a0f.k0b8f0d.m0b8i.m0c8h0a.m0c8g0a.n0d8e0a.o0d8c7b0a.o0b8a7c8a7a0a.p0c8d0a.q0b8e0a.q0b8d0a.r0b8d0a.r0b8c0a.r0b8c0a.q0c"
      "8c0a.p0c8c0a.p0c8c0a.q0b8e0a.q0b8e0a.r0a8d0a.s0b8b0a.u0b.e" },
    { 24, 29, 0, 3,
      ".l0c.l0d.a0e8a3a.d0a.f0c8b0b8d0a3a.c0a3a0a.e0a3a0b8b3e0b.c0aFa0a.f0a.a0b8a3aEb3aEa8a0a.c0a3a0a.i0a8g0a.d0a.j0b8g0a.n0b8e0d.m0b8d0c8a0a.n0b8c0d.o0b8a0f"
      ".n0c8b0d8a.m0c8h.m0b8h0a.m0b8b0b8d7a0b.k0b8b0c8a7b0d.j0b8b0c7a8f0a.i0b8b0a.a0b8g0a.i0a8b0a.b0d8d0a.i0b8a0a.c0c8d0a.i0b8b0a.c0b8c0a.j0b3b0a.b0b8c0a.l0a"
      "3c0c8c0b.l0a3bFa0b8c0b.m0a7a0d8c0b.n0a.b0c8c0b.r0b8c0a.t0b8a0a.v0a.f" },
    { 24, 32, 8, 0,
      ".m0b.a0b.q0b8b0a8b0a.o0b8d0a3b0c.k0d8c0dFa3a0a.i0a3a0a1a3b0a8a0a.b0a3c0a.g0aEa3a0a3b0b8b0a.a0a3c0a.g0a8c0c8c0a.a0b8a0a.h8j0a.a0a8b0a.d0a.c8i0a.a0b8b0a"
      ".c0aFa0b.a0a8g0d8b0a.d0a3c0c8e0c8c0a.e0a3bFa0d8i0a.f0a3b0a8m0a.g0c8k0b.i0d8g0b.l0e8d0b.o0e8b0a.o0b8b0e.n0c8c7b0a.n0c8f0a.n0c8d0b.n0c8d0a.p0c8c0a.q0c8c"
      "0a.q0c8c0a.r0b8c0a.r0c8b0a.r0c8c0a.p0c8d0a.o0c8d0a.p0b8c0b.q0e.q" },
    { 24, 29, 8, 3,
      ".o0b.a0b.h0a.h0c8a0a3b0a.f0aFa0a.f0c8c0a3b0a.e0a3aFa0a.d0c8d0c.f0a3b0a.c0a3a0a1a3b0a8a0a.h0a3b0a.a0bEa3a0a3b0b8b0a.h0a8b0c8c0c8c0a.h0a8c0b8i0a.h0b8c0b"
      "8g0a.j0a8e0a8d0b.k0b8h0b.m0a8j0a.l0b8j0a.l0b8i0a.l0c8d0a8c0a.k0e8b0b8c0a.j0d7a0b8a0b8c0a.i0c8d7b0b8c0a.h0c8f0a.a0a8b0a.i0b8e0b.b0a8b0a.j0b8b0c.c0a8b0a"
      ".k0a8d0a.b0a3a0a8a0a.k0b8c0a.b0a3b0a.l0c8c0a.a0a7a3a0a.k0c8d0a.b0aFa0a.k0b8d0a.d0a.k0b8c0b.q0e.z.n" },
    // ---- skin 11: Vorticon mom (Paso K4-75d: from the Vorticons levels of NetKeen) ----
    { 24, 32, 0, 0,
      ".c0e.f0d.i0a3d0a.d0a8a3c0a.i0a8a3c0e3b0b.k0b3a0a8a3d0b.o0a8a0a3a0a3a0a3a0a.o0a3bFa6a3aFa6a0a.o0a8a3aFa6a3aFa6a3a0a.n0a3i0a.m0a3h0a8a0a.l0a8a3a0b3d0c.m"
      "0a3a0h.n0a8a3a0bFa0aFa0a.o0a6cEa0c.o0a6bEd6a0a.o0a3a6aEe0a.n0a3c6a0aEd0a.m0a3c0a6aEd0a.m0a3c0a6aEd0a.m0a3b0a8a0bEa0b.n0a3c6a0a6aEa6a0a.o0a3d6aEb0a3a0a"
      ".n0a3d0aEa0aFa0a.n0bFa8aFa0aEa0b.n0a6b0aEa0bEa0a.o0a6cEd0a.o0a6bEe0a.n0b6cEd0b.m0a6cEb6a0b3a8a0c.j0a6e0b3d7b0a.i0a6c0a3b8a0b3b.aFa0a.k0a3f7b0a.n0a8a3e"
      ".aFa0a.f" },
    { 24, 30, 0, 1,
      ".i0e.a0b.p0a3d0b3a0a.p0a8a3d0b.q0b3a0a3c0a.q0a8a0a3b0b.p0a3dFa6a3a0a.n0a8a3dFa6a3b0b.l0a3j0b.k0a3j0a8a0a.k0a8a3b0b3e0b.k0b3b0h.l0a6cEa6a0cFa0a.l0a6bEd"
      "6a0a.a0a.m0a6aEb0aEd0a.m0a3b6a0a6aEd0a.m0a3c0a6aEd0a.m0a3c0bEb0c.m0a3e0c3a0a.m0b3e0c.n0d3d0b.n0a6a0a6a0aFa7aFa0b.n0b6a0a6a0cEa0a.m0a8a3a0a6cEc0a.l0b3b"
      "8a6bEd0a.k0a6a0a3c8a6bEb0a.l0c8a3b0a6aEb0a.l0a8a3a8a0a3c0a6a0a.m0a3c0bFa3a0b.n0a8a3b0aFa7a0a.q0a8a3b0bFa0a.j" },
    { 24, 30, 0, 2,
      ".j0c.a0c.p0a3c0b3b0a.p0a3c0b3a0a.p0b3f0a.p0b3bFa6a3aFa0a.o0a3cFa6a3aFa6a.n0a3i0a.m0a3h0a8a0a.l0a3c0c3c0b.l0a8a3c0f.m0e3a0aFa0aFa0a.k0b6aEa6aEb6a0e.j0a"
      "3bEa6aEe0c.j0a3c6aEf3c0a.h0a3c8a0aEfFa8a3a0a.h0a3b0a8a6aEe0a8bFa0a.h0a3a0eEb0c8a0b.j0a3cBa0aEc0c.l0aFa8aFa0bEc0b.n0c6aEd0a.k0e6dEc0a.j0a8a3a8a6b0a6bEa"
      "6aEc0a.i0a3c6b0a6cEa6aEc0a.h0a8a3b0a6c0a6bEd0a.i0a3c0b6b0a6bEc0a.j0a3b8a0b6a0a6aEc0a.j0aFa7a3a0a.b0b6bEb0a.k0c.d0a8a3b8a0c.o0a3f7b0a.n0a8a3e0aFa0a.d" },
    { 24, 32, 0, 0,
      ".e0e.a0b.p0a3d0b3a0a.p0a8a3d0b.q0b3a0a3c0a.q0a8a0a3b0b.p0a3dFa6a3a0a.n0a8a3dFa6a3b0b.l0a3j0b.k0a3j0a8a0a.k0a8a3b0b3e0b.k0b3b0h.l0a6cEa6a0cFa0a.l0a6bEd"
      "6a0a.a0a.m0a3a6aEe0a.n0a3c0aEd0a.n0a3c0aEd0a.n0a3c0a6aEb0a.o0a3c8a0aEb0a.o0a3d0d.p0a3f0a.o0d3d0a.o0a6b0bFa7aFa0a.n0a6a0b6b0cEa0a.l0b6dEa6aEc0a.k0a8b0b"
      "6cEc0a.l0a8a3a0a6bEc0b.n0a8a6bEa6aEa0a.o0a8a3a6cEa0a.p0a3cEa6a0a.q0a8a3c0a7a0a.q0a3dFb0a.q0a8a3b0aFa0a.m" },
    { 24, 29, 0, 2,
      ".j0d.s0a8a0a3b0a.s0b3c0b.q0c3d0a.p0a3a8a0a3bFa6a.o0a3fFa6a0a.n0a3i0b.l0a3j0b.k0a8a3i0b.l0a8a3d0e.j0h8a3a0bFa0a.h0b8a6b8b6aEa6a0eFa0a.f0a8a3a6gEb0b3c0a"
      ".f0a8a3a0b6dEa6a3b0a3cFa0a.f0a8a3a0a8a6d3f0b.h0c8a6c0a3e0a.k0b6dEa0e.m0a6cEb0a.q0a6dEa0a.q0a6cEb0a.p0a6cEd0a.m0b6cEa6aEd0a.k0a8a6eEf0a.i0a8a3a6bEa6aEb"
      "6bEc0a.i0a3cEa6aEa6aEa6cEb0a.i0a8a3c0b6bEa6aEa6aEa0b.i0a3c0a.b0a8dEa8a3a0a.i0aFa7a0a.b0a3g7a0a.i0b.d8a3e.aFa0a.c" },
    { 24, 32, 0, 0,
      ".c0e.a0b.p0a3d0b3a0a.p0c3a0a3c0a.q0a8a3a0a3a0b.p0a8a3cFa6a3a0a.o0a3dFa6a3b0b.m0a3i0c.k0a3i0a8a0d.h0b3b0b3e0b3c0a.f0b3c0h3e0a.d0a6bEb6c0bFa0aFa0cFa8aFa"
      "0a.c0a3a8a6aEf6b0b.c0c.c0a3c6bEg0a.j0a3b0b6aEg0a.i0a3c0a.a6aEf6a0a.i0a3c8a.a0a6bEe0a.i0a3c0c6aEg0a.i0a3d0a6bEf6a0a.h0a3b8aFa0a6aEh0a.h0aFa8a0b6cEg6a0a"
      ".h0b.a0a6bEi0a.j0a6bEa6aEh0a.i0b6aEa6aEi0a.h0a8a6cEb6aEb6bEb0a.h0a8a3a6cEa6aEa6cEb6a0a.h0a3b6g3d0a.i0a3c8a0b.b0a8a3d0a.h0a8a3d0a.c0a8a3bFa0a.i0a8a3b7a"
      "0a.d0bFa7a0a.j0bFa0a.g0b.m0a.z.p" },
    { 24, 32, 0, 0,
      ".d0d.f0d.j0a3b8a0f3c0a.k0a3b8a3d8a0a3a0a.m0a3a0a3a0a3a0a3a0b.o0a3aFa6a3aFa6a0a.p0a3aFa6a3aFa6a0a.p0a3g0a.o0a3f0a8a0a.n0a8a3a0a3c0c.k0c6a0a3a0b3d0a.j0a"
      "3b6aEa8b3a0e3a0b.f0b3c6bEb8a0aFa0aFa0a3c0a.d0a3c0a8a6aEa6aEc0d3d0a.c0a3cFa0a6bEg0c3c0a.b0a3bFa0a.a0a6aEg0a.a0aFa0aFa0a.b0aFa0b.c0aEg0a.b0a.a0a.d0a.d0a"
      "6dEb6b0a.n0a6bEf0b.l0a6aEa6aEg0a.l0a6bEh0a.i0c6bEj0a.g0a8a6cEa6aEi0a.f0a8a3a6bEa6aEf6aEc0a.f0a3b6aEa6aEa6aEd6aEd0a.f0a3c6aEa6aEc6bEa6aEb0a.g0a8a3b8a3a"
      "0a.c0a6e0a.h0a3d0a.c0a3c6a0a.i0a8a7b3a0a.c0a3d0a.j0b7a0a.d0a8a3c0a.j0aFa0a.f0a8a3aFa0a.k0a.h0aFa7a0a.u0b.i" },
    { 24, 32, 0, 0,
      ".f0d.f0d.j0a3b8a0f3c0a.k0a3b8a3d8a0a3a0a.m0a3a0a3a0a3a0a3a0b.o0a3aFb3aFb0a.p0a3aFa6a3aFa6a0a.p0a3g0a.o0a3f0a8a0a.j0e8a3a0a3c0c.g0c3c0a6a0a3a0b3d0a.f0a"
      "3c0a3b6aEa8b3a0f.e0a3bFa3a0a3a0a6bEa6a8a0aFa0aFa0a3a0a.d0aFa0e6bEe0d3b0a.d0a.e0a6bEf3d0a.k0a6aEf0b3c0a.j0a6cEb6b0a.a0a3c0a.h0a6bEf0a.a0aFa3c0a.f0a6bEg"
      "0a.b0cFa0a.e0a6bEa6aEg0a.d0a.e0b6aEa6aEh6a0a.h0a8a6cEf6aEc0a.g0a8a3a6bEa6aEi0a.g0a3c6bEd6aEa6aEd0a.f0a3c8a0a6dEa6cEc0a.f0a8a3c0a.c6fEb0a.g0a8a3b0a.f0a"
      "8a3a6aEa0a.h0aFa7a0a.f0a3c8a0a.g0aFa7a0a.g0a3d0a.h0b.h0a8a3c0a.s0a8a3aFa7a0a.t0bFa0a.v0a.d" },
    { 24, 32, 0, 0,
      ".e0e.e0d.j0a3d0e8a3c0a.j0a8a3a0a3d0a3b0b.l0d3a0a3a0c.o0a6aFa3a6aFa3a0a.p0a6aFa3a6aFa3b0a.n0a3h0a.m0a8a0a3g0a.m0c3b0b3c0a.m0g3b0a.o0aFa0aFa0a3b8a0a.p0c"
      "6aEc0a.p0a6aEd6aEa0a.n0aEe6aEa3a0a.n0aEd0a6b3b0a.m0aEa6aEb8a0a3c0a.m0a6bEb8a0a3c0a.n0a6d8a0a3b0a.n0a6e3c0a.m0a3a6d3d0a.l0a3a0a6c3d0a.m0aFa0a6a0a3d0a.o"
      "0b6a0aFa8aFa0b.p0a6b0aEa0aEa0a.p0a6bEd0a.p0a6bEd0a.o0b6cEc0a.l0c8a3a0a6bEc0a.k0a7b3d0b6bEa0a.k0aFa.a3b0b8a3b0b.o0a7b3f0a.n0aFa.a3e8a0a.h" },
    { 24, 30, 0, 1,
      ".g0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0b.p0b3b0a8a0a.p0a3a6aFa3d0a.m0b3b6aFa3d8a0a.k0b3j0a.j0a8a0a3j0a.j0b3e0b3b8a0a.l0h3b0b.m0aFa0c6bEc0a.n0a.a0a6b"
      "Ea6bEb0a.n0a6d0a6bEa0a.n0a6e0a6a3b0a.m0a6e0a3c0a.m0c6b0b3c0a.m0a3a0c3e0a.n0c3e0b.n0b3d0d.n0bFa7aFa0a6a0aEa0a.n0a6a0cEa0aEa0b.n0a6dEb0a3a8a0a.m0a6cEa6a"
      "Ea8a3b0b.m0a6d8a3c0aEa0a.m0a6c0a3b8a0c.n0a6a0a3c0a8a3a8a0a.n0b3aFa0b3c0a.p0a7aFa0a3b8a0a.o0aFa0b3b8a0a.f" },
    { 24, 30, 0, 2,
      ".g0c.a0c.p0a3b0b3c0a.o0a3a0b3c0a.o0a3f0b.n0aFa3a6aFa3b0b.o6aFa3a6aFa3c0a.n0a3i0a.l0a8a0a3h0a.l0b3c0c3c0a.m0f3c8a0a.m0aFa0aFa0g.n0d6bEd0b.l0c6bEa6aEa6a"
      "Ea3b0a.j0a3c6eEb3c0a.i0a3a8aFa6f0a8a3c0a.h0aFa8b0a6f8a0a3b0a.i0b8a0c6b0e3a0a.k0c6c0aBa3c0a.m0b6bEa0bFa8aFa0a.n0a6cEa6a0c.o0a6bEa6aEc0e.j0a6dEa6aEa0aEb"
      "8a3a8a0a.h0a6dEc6a0aEa6a3c0a.h0a6cEa6aEa0a6c0a3b8a0a.h0a6dEa0a6b0b3c0a.j0a6bEa6a0a6a0b8a3b0a.k0a6cEa0b.b0a3a7aFa0a.h0c8a3b8a0a.d0c.h0a7b3f0a.n0aFa0a3e"
      "8a0a.j" },
    { 24, 32, 0, 0,
      ".k0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0b.p0b3b0a8a0a.p0a3a6aFa3d0a.m0b3b6aFa3d8a0a.k0b3j0a.j0a8a0a3j0a.j0b3e0b3b8a0a.l0h3b0b.m0aFa0c6bEc0a.n0a.a0a6d"
      "Ea6aEa0a.o0a6cEa6b3a0a.o0a6d0a3c0a.n0a6d0a3c0a.o0a6c0a3c0a.o0a6b0a8a3c0a.o0d3d0a.o0a3f0a.p0a3d0d.o0aFa7aFa0b6b0a.n0a6a0c6b0bEa0a.m0a6eEa6aEb0b.m0a6eEa"
      "0b8b0a.m0b6dEa0a3a8a0a.o0a6bEa6aEa8a0a.q0a6bEa6a3a8a0a.q0a6b3c0a.p0a7a0a3c8a0a.o0aFb3d0a.p0aFa0a3b8a0a.d" },
    { 24, 29, 0, 2,
      ".j0d.s0a3b0a8a0a.p0b3c0b.p0a3d0c.p6aFa3b0a8a3a0a.o0a6aFa3f0a.l0b3i0a.k0b3j0a.k0b3i8a0a.l0e3d8a0a.m0aFa0b3a8a0h.i0aFa0e6dEb6a8a0b.g0a3c0b6bEa6aEe3a8a0a"
      ".e0aFa3c0a3b6bEa6aEb0b3a8a0a.f0b3f6bEb6a0a3a8a0a.i0a3e0a6bEa6a0c.k0e6bEc0b.p0a6cEb0a.q0a6bEc0a.q0a6aEa6aEb0a.p0a6cEc6a0a.n0a6cEe6a0b.k0a6cEc6aEd8a0a.j"
      "0a6dEc6aEc3a8a0a.i0a6cEa6aEa6cEa3c0a.h0b6g0b3c8a0a.g0a3a8a6a8d0a.b0a3c0a.g0a7a3g0a.b0a7aFa0a.h0aFa.a3e8a.d0b.f" },
    { 24, 31, 0, 0,
      ".m0b.a0e.o0a3a0b3d0a.n0a3c0a3a0c.o0b3a0a3a8a0a.p0a3a6aFa3c8a0a.m0b3b6aFa3d0a.k0c3i0a.h0d8a0a3i0a.g0a3c0b3e0b3b0b.f0a3e0h3c0b.e0aFa8aFa0cFa0aFa0b8a6bEd"
      "0a.e0c.c0b6bEa6aEe8a3a0a.j0a6aEg6b3c0a.i0a6aEg0c3b0a.i0a6bEe6a0a.a0a3c0a.i0a6bEb6c0a.a8a3c0a.h0a6bEe6a0c3c0a.g0a6bEf6a0a3d0a.h0a6bEf6a0aFa8a3b0a.g0a6b"
      "Eh6a0b8aFa0a.g0a6cEg6a0a.a0b.h0a6bEi6a0a.j0a6cEa6aEg0b.j0a6aEa6aEa6aEg8a0a.i0a6fEa6aEd3a8a0a.i0a3d6eEb3b0a.h0a3d8a0a.b0b8a3c0a.h0aFa3b8a0a.c0a3d8a0a.h"
      "0a7aFa0b.d0a7a3b8a0a.j0b.g0aFa0b.u0a.e" },
    { 24, 32, 0, 0,
      ".f0d.f0d.j0a3c0f8a3b0a.k0a3a0a8a3d8a3b0a.m0b3a0a3a0a3a0a3a0a.o0a6aFa3a6aFa3a0a.p0a6aFa3a6aFa3a0a.o0a3g0a.n0a8a0a3f0a.n0c3c0a3a8a0a.n0a3d0b3a0a6a0c.i0b"
      "3a0e3a8bEb3b0a.g0a3c0aFa0aFa0a8aEc6a3c0b.d0a3d0dEd6a0a8a0a3c0a.b0a3c0cEg0cFa3c0a.b0aFa0aFa0b6aEg0a.b0aFa3b0a.c0a.a0a.a0a6aEf6a0a.c0bFa0a.h0a6bEb6d0a.d"
      "0a.i0a6aEf6a0a.m0a6bEg6a0a.l0a6bEh0a.k0a6bEa6aEh0c.h0a6cEk6a0a.g0a6bEa6aEa6aEi8a0a.f0a6cEa6aEa6aEa6aEe3b0a.g0a6cEa6cEa6aEa6aEa3c0a.g0a6e0a.c0a3a8a3b8a"
      "0a.h0a6a3c0a.c0a3d0a.i0a3d0a.c0a3a7b8a0a.i0a3c8a0a.d0a7a0b.j0aFa3a8a0a.f0aFa0a.j0a7aFa0a.h0a.l0b.m" },
    { 24, 31, 0, 0,
      ".d0d.f0d.j0a3c0f8a3b0a.k0a3a0a8a3d8a3b0a.m0b3a0a3a0a3a0a3a0a.o0aFb3aFb3a0a.p0a6aFa3a6aFa3a0a.o0a3g0a.n0a8a0a3f0a.n0c3c0a3a8a0e.j0a3d0b3a0a6a0a3c0c.g0f"
      "3a8bEb3b0a3c0a.e0a3a0aFa0aFa0a8a6aEb6a0c3aFa3b0a.c0a3b0dEd6a0a.b0dFa0a.c0a3c6aEf6a0a.f0a.c0a3c0a6aEf6a0a.i0a3c0b6aEd6c0a.h0a3cFa0a.a0a6bEe6a0a.g0aFa0c"
      ".b0a6aEh0a.g0a.d0a6cEg6a0a.j0a6cEi0b.i0a6bEa6aEi0a.i0a6cEi6a8a0a.g0a6cEa6aEa6aEa6aEa6aEa6a3b0a.g0a6fEa6d0a8a3b0a.g0a6h.b0a3c8a0a.g0a6b3a8a0a.e0a3b8a0a"
      ".h0a8a3c0a.e0a7aFa0a.i0a3d0a.f0a7aFa0a.h0a3c8a0a.g0b.h0a7aFa3a8a0a.r0aFa0b.q" },
    { 24, 30, 0, 2,
      ".z.h0e.p0c3a0b8a3a0c.k0b3a0a3aFa0cFa3a0a3a0b.h0a8a3b0a3g0a3c0a.g0a3a0b3c0c3c0b8a0a.h0a.a0a3b0aFa3aFa0a3b0a.a0a.l0a3g0a.o0a3g0a.o0b8a3d0b.n0a6aEb0c6aEb"
      "0a.l0a6aEi0a.l0a3aEa6aEe6aEa3a0a.j0a3b8a6aEe8a3b0a.j0a3b8a6aEe6a3b0a.j0a3b0a6cEa6b0a3b0a.j0a3a8a0a6aEe0a3b0a.j0a3a0a8a6aEe0a3b0a.j0a8a3b0aEe6a3c0a.i0a"
      "3c0aEe6aFa3aFa0a.i0aFa3aFa0aEf0c.k0b6bEf0a.n0a6aEg0a.n0a6bEf0a.m0a6bEg6a0a.l0a6cEg0a.l0a6bEa6aEa6aEd0a.j0c8a3d8a3e0a.h0a7bFa3e8a3d7b0a.g0aFa0a8a3d8a0a"
      "8a3c8aFa0a.d" },
    { 24, 32, 0, 0,
      ".e0d.g0e.h0a3c0a.a0c.a0a8a3c0a.i0a8a3j8a0a.j0b3a0a3a0a3a0a3a0a3a0b.l0a3aFa6aFa3aFa6aFa3a0a.m0a3aFa6aFa3aFa6aFa3a0a.m0a8a3h0a.n0a3b0b8a3c0a.n0a3b0c3b0a"
      ".o0a8a0a3c0a3a0a.p0h.o0a8a0aFa0aFa0a6a0a.n0a6aEb0c6aEb0a.l0a6aEi0a.l0a3aEa6aEe6aEa3a0a.j0a3b8a6aEe8a3b0a.j0a3b8a6aEe6a3b0a.j0a3b0a6cEa6b0a3b0a.j0a3a8a"
      "0a6aEe0a3b0a.j0a3a0a8a6aEe0a3b0a.j0a8a3b0aEe6a3c0a.i0a3c0aEe6aFa3aFa0a.i0aFa3aFa0aEf0c.k0b6bEf0a.n0a6aEg0a.n0a6bEf0a.m0a6bEg6a0a.l0a6cEg0a.l0a6bEa6aEa"
      "6aEd0a.j0c8a3d8a3e0a.h0a7bFa3e8a3d7b0a.g0aFa0a8a3d8a0a8a3c8aFa0a.d" },
    { 24, 32, 0, 0,
      ".d0e.f0e.h0a3c8a0f8a3c0a.i0a8a3c0a3f8a0a.j0b3i0b.m0a3a0a6a0a3a0a6a0a3a0a.m0a3aFa6aFa3aFa6aFa3a0a.m0a8a3h0a.n0a3c0b8a3b0a.n0a3c0c3a0a.o0a8a0a3e0a.p0h.n"
      "0b8a0bFa0aFa0b.m0a6bEb0dEb0a.b0d.e0a3a6aEi0a.a0a3c0a.e0a3bEa6aEe6aEa3a0bFa3aFa0a.d0a3c8aEg6a3a0a3c0a.e0a3c8aEg6a3d0a.f0a3b0a6aEc6aEa6c3c0a.g0a8a3b0a6c"
      "Ec0a.a0c.h0a3c0a6aEe0a.l0aFa3aFa0aEe0a.n0b6bEe0a.cFa.j0a6bEf0a.n0a6aEa6aEf0a.m0a6bEg0a.m0a6cEg0a.l0a6bEa6aEf0a.m0a6bEh0a.l0a6cEg0a.k0c8a3c8a3d0a.j0a7b"
      "Fa3d8a3b7b3a0a.i0aFa0a8a3c8a0a8a3a8aFa3a0a.e" },
    { 24, 20, 0, 12,
      ".c0c3b0a.a0c.a0a8a3a0c.g0a3b8a3l0a.h0a3a0a3a0a3a0a3a0a3a0a3a0a8a0a.j0b3aFa6aFa3aFa6aFa3a0b.k0b3aFa6aFa3aFa6aFa3a0a.k0a3bFa0a3g0a.i0b8a3c0a3a0b8a3c0b.g"
      "0a3a0a3c7a0a3a0c3c0a3a0c.d0a3c0c3a0a3c0b3a0a3b0a3a0a.c0a3d0b3a0e3a0b3a0aFa3b0a.c0c8b6a0bFa0aFa0a8a6b0b3c0a.e0b8cEa0c6b8c0a7a3a0a.e0a6dEg6bEa0c.e0a6bEa"
      "6aEa6bEc6bEb6aEa0a.e0a6bEc6aEf6aEe0a.d0a6aEa6aEa6aEh6aEa6aEc0a.c0a6bEa6aEa6aEa6aEi6a0b.c0a8a3d8a6cEa6aEd8a3c0a.b0a8a7aFa3d0a.f0a8a3b7b3a0a.a0a8aFa8a3c"
      "8a0a.f0a8b3a0aFa8a0a.a" },
    { 24, 28, 0, 4,
      ".g0d.e0d.k0a3b8a0e8a3b0a.k3a0a3b8a3c0a3b0a.n0b3a0a3a0a3b0b.n0aFb3aFb3a0a.o0a3aFa6a3aFa6a3a0a.o0a3g0a.n0a8a0b3e0a.n0d3b0a3b0a.j0e8a3c0a3c0a.i0a3d0e3a0a"
      "3a8aEa0a.g0a3b0a3a0a3a0aFa0aFa0a8a6aEb3a0a.f0aFa0bFa0b3a0cEb6b3b0a.g0a.b0a.b0aEf6a3c0b.k0a6aEe6b3d0a.k0a6bEb6b0a3a0a3c0a.k0aEe0aFa0bFa0aFa0a.i0a6bEe0a"
      ".b0a.a0a.i0a6bEa6aEd0a.n0a6aEa6aEf0a.m0a6bEc6aEc0a.n0a6bEa6aEa6aEb0a.n0a6aEa6aEa6aEd0a.k0b8a3cEa8a6aEc0a.j0a7aFa3d8a0a6aEa6aEa8a0a.i0aFa0a.e0a8a3d0a.j"
      "0a.f0a3e0a.r0a7aFa3a8a0a.c" },
    { 32, 24, 0, 1,
      ".i0c.a0e.a0d.p0b3a8a3a8a3e8a3b8a3a0a.o0a3c8a0aFa0a3a0aFa0a8a3b0b.q0a3aFa6a8aFa3aFa6a8aFa3a0a.t0aFa6bFa3aFa6bFa3a0a.t0a8aFb8a3a8aFb8a0a.d0a.j0a.a0a.c0a"
      "8c3c8b3a0a.a0aFa0aFa0b.g0aFa0aFa0a.c0a3b0b8a3c0a.a0a3dFa0a.f0a3c0b.b0a3b0c3b0a.a0a3e0a.f0aFa3e0d3e0c3b8a3cFa0a.f0a3b8a3d0i3d8a0c.h0c3e6a0aFa0aFa0aEa3d"
      "0b.o0a3a8a6aEb0cEb6a3a.g0b.l0b6aEb6aEb6a0b.f0a7aFa0a.d0b.d0e6c0bEb0b.c0a3a7a0a.d0a7aFa0a.b0aEd8a6bEa6aEa6aEc0a.a0a8a3b0a.e0a7a3a0bEc6aEa6aEa6bEa6aEc6a"
      "Ea0a3b8a3a0a.e0a3c8a0aEa6aEa6aEa6aEa6cEd3a8a3a8b0a.f0a8c3b8aEa6a0a6aEa6aEa6aEb6aEa6a3b8c0a.g0a8c3b8a0b6bEa6b0a6b0b3b8c0a.g0a8d3b0a.a0h.b0a8a3b0a.i0a8c"
      "3a8a0a.l0c.k0a8b3a0a.z.b0c.v" },
    { 24, 25, 0, 7,
      ".c0c.a0e.a0c.i0b3a8a3a8a3e8a3b8a0b.f0a8a3c8a0aFa0a3a0aFa0a8a3c0a.g0c3aFa6a8aFa3aFa6a8aFa0c.k0aFa6bFa3aFa6bFa0a.m0a8aFb8a3a8aFb8a0a.m0a8c3c8b3a0a.n0a3b"
      "0b8a3c0a.n0a3b0c3b0a.n0c3e0b.m0a6b0g6a0a.l0a3a6a8a0aFa0aFa0a6b3a0a.k0a3bEa6a0c6b3b0a.k0a3b0b8b0b3b0a.l0a3j0a.m0a3aFa0aFa3bFa3a0a.o0a3c8a3b0b.n0a6a0fEa"
      "0a.n0a6d0a6bEa0a.m0a6bEc0a6aEb0a.l0a6bEa6aEa6dEb0a.k0a8a6bEa6aEa6bEa6aEa6a0a.i0a3b6c0a6a0aEa6cEa8a0a.h0a3c0b8a0a.a0c6a3b0a.i0a3bFa7a0a.b0a7aFa3b0a.h" },
    { 32, 30, -8, 2,
      ".z.x0b.a0c.y0a3a0b3c0a.w0a3a0b3b8a0a.w0c3c8a0a.w0c3b0a3a0a.w0b6aFa0a3a0a8a0a.t0c3h8a.t0b3j0a.s0a8a0a3i0a.s0aFa0aFa0c3e0a.t0g3c8a0b.t0a3eEf0a.t0c6aEc0a"
      "6bEb.v0aEd6a0a6a3b0a.u0aEd6a0a3c0a.t0bEc6a0b3c0a.s0a3a0a6c0a3e0a.r0aFa3b0a6a0a3e0b.s0bFa0b3d0c.v0cFa7aFa0a6a0aEa0a.v0a6a0c6aEa6aEa0b.u0a6f0a6a0aEa0b.s"
      "0a6gEa6aEc0b.q0a6d0a6aEa6aEa6aEb3a8a0a.p0a6gEa6aEa6aEa3b0a.o0c6c0a6c0a6aEa3b8a0a.n0a3e8a0a.b0a7aFa3c0a.n0a7aFa3f0a.a0aFa0a3a8a0a.o0aFa.a8a3d8a0a.b0a.a"
      "0b.c" },
    { 32, 31, -8, 0,
      ".z.w0b.a0c.y0a3a0b3c0a.w0a3a0b3b8a0a.w0c3c8a0a.w0c3b0a3a0a.w0b6aFa0a3a0a8a0a.u0b3h8a.t0b3j0a.s0a8a0a3i0a.s0aFa0aFa0c3e0a.t0g3c8a0c.s0a3e6bEe0a.s0d6aEh"
      "0a.t0a6aEd6a0a6a3c0a.s0a6aEe6a0b.a3b0b.q0a6aEf6a0c3c0a.p0b6bEb6b0aEa6aFa3c0a.q0a6cEb6aEa6b0aFa3b0a.q0a6bEd6aEa6a0cFa0a.p0a6dEf6a0a.a0a.q0a6cEh0a.s0a6b"
      "Ea6aEg6a0a.r0a6cEa6aEg0b.r0a6cEi8a0a.q0a6dEa6aEf3a8a0a.q0a3dEa6aEa6aEc3b0a.p0a3d8a0a.b0b8a3c0a.p0aFa3b8a0a.c0a3d8a0a.p0a7aFa0b.d0a7a3b8a0a.r0b.g0aFa0b"
      ".c" },
    { 32, 29, 0, 2,
      ".h0b.k0c.p0a3a0b.g0b3b0a.q0a3b0a.a0c.a0a8a3a8a0a.r0a8a3j0a.t0a3i0a.u0a3a0a3e0a3a0a.u0a3aFb0a3a0aFb3a0a.c0c.o0a8aFa6aFa3aFa6aFa3a0d3c0a.l0d3h0a3g0a.h0c"
      "3b6a0a3b0b8a3b0aEa3c0bFa0aFa0a.f0a3e6a0b3a0c3a0b6a3a0b.b0a.a0a.f0a3c0c6b0g6b0a.l0aFa0aFa0a.c0a6a0bFa0aFa0bEa0a.n0a.a0a.e0a6a0eEc0a.u0a6aEa0cEd0a.u0a6a"
      "Eh0a.v0a6bEc6b0a.w0a6aEg0a.u0a6cEa6aEe0a.s0a6cEa6aEg0a.r0a6dEi0a.p0a6bEa6aEe6aEa6aEb3a0a.o0a6cEa6aEa6aEa6aEa6d3a0a.o0a6bEa6cEa6c0a1a3a1a3a0a.n0a3b6g.b"
      "0a3c0a.o0a1a3b0b.f0a3a7a3a0a.p0a1aFa3a0a.g0aFa0a.q0aFa7a0a.i0a.s0b.t" },
    { 24, 40, 0, -8,
      ".z.z.z.e0c.u0b8a.t0e.s0a3c0a.r0a3e0a.p0a3b0c3b0a.n0b3a0aFa0aFa0a3a0b.k0b3a0a3a0e3a0a3a0b.h0a8a3a0a3a0g3a0a3b0a.g0a3a0b3b0e3b0b8a0a.h0a.a0b3g0b.a0a.l0a"
      "3g0a.o0b8a3d0c.m0a6bEa8a0b8a6aEa6a0a.k0a3a6aEa6eEc3a0a.j0a3a8a6aEa6aEe6a3b0a.h0a3b0aEi0a3a0a.h0a3b0aEi0a3b0a.f0a3b0b6aEg0b3b0a.d0b3c0b6dEa6c0b3c0a.c0a"
      "3c0a.b0a6bEc6aEa0a.a0a3c0a.a0aFa0aFa0a.c0a6bEd6a0a.a0bFa0aFa.b0a.a0a.c0a8a6aEf0a.c0a.a0a.h0a6aEa6aEf0a.l0a6aEa6aEg0a.l0a6bEh6a0a.k0a6aEa6aEh0a.j0a6aEa"
      "6aEc6aEa6aEa6aEa0a.j0a6bEa6aEa6aEa6b8a3a6a0a.j0a6aEa6f0a3c8a0a.i0a6b3a8a0a.c0a3d0a.i0a8a3c0a.d0a8a3c0a.h0a3d0a.e0a8a3aFa7a0a.g0a3c8a0a.f0d.g0a7aFa3a8a"
      "0a.r0aFa0c.t0a.q" },
    { 24, 40, 0, -8,
      ".z.z.z.z.z.x0c.u0b8a.t0e.s0a3c0a.r0a3e0a.p0a3b0c3b0a.n0b3a0aFa0aFa0a3a0b.k0b3a0a3a0e3a0a3a0b.h0a8a3a0a3a0g3a0a3b0a.g0a3a0b3b0e3b0b8a0a.h0a.a0b3g0b.a0a"
      ".l0a3g0a.o0b8a3d0c.m0a6bEa8a0b8a6aEa6a0a.k0a3a6aEa6eEc3a0a.j0a3a8a6aEa6aEe6a3b0a.h0a3b0aEi0a3a0a.h0a3b0aEi0a3b0a.f0a3b0b6aEg0b3b0a.d0b3c0b6dEa6c0b3c0a"
      ".c0a3c0a.b0a6bEc6aEa0a.a0a3c0a.a0aFa0aFa0a.c0a6cEc6a0a.a0bFa0aFa0a.a0a.a0a.c0a8a6bEe0a.c0a.a0a.h0a6bEg0a.m0a6aEa6aEf0a.l0a8a6bEa6aEe6a0a.k0a6bEa6aEg0a"
      ".j0a8a6aEa6aEa6aEf0a.j0a6cEa6aEg0a.j0a8a6aEa6cEf6a0a.i0a6eEa6aEa6aEb6b0a.h0a8a3b6f0a8a3d0a.f0a7b3d0a.c0a3c0a7b0a.e0aFa0a8a3b8a0a.c0a8a3a8a0a8aFa0a.b" },
    { 32, 30, 0, 2,
      ".z.n0c.a0b.y0a3c0b3a0a.y0a8a3b0b3a0a.y0a8a3c0c.y0a3a0a3b0c.x0a8a0a3a0aFa6a0b.w8a3h0c.s0a3j0b.s0a3i0a8a0a.s0a3e0cFa0aFa0a.r0b8a3c0g.r0a6bEd3e0a.s6bEb0a"
      "6aEc0c.s0a3b6a0a6aEd0a.u0a3c0a6aEd0a.u0a3c0bEc6a0b.t0a3e0a6aEb0a3a0a.s0b3e0aEa0a3bFa0a.s0c3d0bFa0b.s0a6a0a6a0aFa7aFa0c.t0b8a6bEa0cEa0a.s0b6a0a6a0a6bEa"
      "6aEb0a.q0bEa6aEa6aEa6dEc0a.p0a8a3a6aEa6e0a6bEb0a.p0a3b6iEc0a.p0a8a3b6b0a6c0a6bEa0c.p0a3cFa7a0a.b0a8a3e0a.p0a8a3a0aFa0a.a0a3fFa7a0a.p0b.a0a.b0a8a3d8a.a"
      "Fa0a.m" },
    { 32, 31, 0, 0,
      ".z.o0c.a0b.y0a3c0b3a0a.y0a8a3b0b3a0a.y0a8a3c0c.y0a3a0a3b0c.x0a8a0a3a0aFa6a0b.w8a3h0b.t0a3j0b.s0a3i0a8a0a.s0a3e0cFa0aFa0a.q0c8a3c0g.q0a6bEa6aEc3e0a.q0a"
      "6bEf6a0d.q0a3c6a0aEf0a.q0b3b.a0bEg0a.p0a3c0c6aEg0a.p0a3cFa6aEa0a6bEc6a0b.p0a3bFa0a6bEg0a.q0aFa0c6aEh0a.r0a.a0a6cEg6a0a.s0a6bEi0a.r0a6bEa6aEh0a.q0b6aEa"
      "6aEi0a.p0a8a6cEb6aEb6bEb0a.p0a8a3a6cEa6aEa6cEb6a0a.p0a3b6g3d0a.q0a3c8a0b.b0a8a3d0a.p0a8a3d0a.c0a8a3bFa0a.q0a8a3b7a0a.d0bFa7a0a.r0bFa0a.g0b.p" },
    { 24, 32, 0, 0,
      ".e0e.a0b.d0b.j0a3d0b3a0a.c0a3a0a.j0a8a3d0b.c0a3a0a.k0b3a0a3c0a.b0a3a0a.l0a8a0a3b0b.b0b.l0a3dFa6a3a0a.n0a8a3dFa6a3b0b.l0a3j0b.k0a3j0a8a0a.k0a8a3b0b3e0b"
      ".j0c3b0i.j0a8a6bEa6aEa0cFa0a3a0a.j0a8a6aEa6aEa3d0a3b0a.i0a8a6cEa3g8a0a.i0a8b6c3f0b.j0a8a6d8b0d.l0a8a6cEa6a0a.p0a8a6bEa6aEa0a.q0a8a6bEb0a.q0a8b6bEb0a.q"
      "6a8a6aEa6aEb0a.o0a8a6a8a6aEa6aEb0a.n0a6a8a6cEc0a.n0a8c6cEb0a.n0a3a0a6cEb0a.p0b8a6aEa6a0a.q0a3b6b0a.r0a8a3c8a0a.r0a3e0a.r0b8aFb0a.u0aFa0a.u0c.i" },
    { 24, 28, 0, 0,
      ".d0e.a0b.d0c.i0a3d0b3a0a.b0a3c0a.i0a8a3d0b.c0a3c0a.i0b3a0a3c0a.b0a3c0a.j0a8a0a3b0c.a0a3b0a.j0a3dFa6a3a0b3c0a.i0a8a3dFa6a3b0a3b0a.j0a3h8a3c0a.j0a3h8a3b"
      "0a.l0a8a3b0b3a8a3c0a.m0a3b0b8a3c0a.n0a6bEa6a3c0a.o0a6cEa3b0a.o0a8a6e0a.p0a8b6b0c.p0a8a6bEc0c.n0a6a8aEg0a.m0a8a6aEa6aEa6aEa6aEb0a.l0b8a6eEa6aEa0a.l0a8c"
      "6a8a6cEb0a.m0a8a6a8a6bEa6aEa0a.o0b8a6aEa6aEa0a.p0a3b6bEa0a.q0a8a3c8a0b.q0a3e0a.r0b8aFb0a.t0bFa0a.u0c.h" },
    { 24, 31, 0, 0,
      ".e0e.a0b.p0a3d0b3a0a.p0a8a3d0b.q0b3a0a3c0a.q0a8a0a3b0b.b0b.l0a3dFa6a3a0a.a3b0a.j0a8a3dFa6a3b0b3a0a.j0a3j0b.k0a3j0a8a0a.k0a8a3b0b3e0b.l0a3b0e3b0b.k0a6a"
      "Ec6a0a3e0a.k0a6aEa6aEa3f0a.l0a6bEa3e0b.l0a8a6b8b3b0b.n0a8a6c0d.o0a8b6bEa6aEa0a.o0a8a6bEd0a.p0a8a6bEa6aEb0a.o0a8b6dEa0a.p0a8c0a6bEa0a.p0c8a6aEb0a.r0a6a"
      "Ea6aEa0a.q0a8a6bEb0a.q0a8a6aEc0a.q0a8a3a6aEb0a.p0a3d8a0a.q0a8a3d8a0a.q0b3e0a.r0b8aFb0a.t0bFa0a.f" },
    { 24, 27, 0, 0,
      ".f0e.a0b.p0a3d0b3a0a.p0a8a3d0b.q0b3a0a3c0a.q0a8a0a3b0b.p0a3dFa6a3a0a.n0a8a3dFa6a3b0b.l0a3j0b.k0a3j0a8a0a.k0a8a3b0b3e0b.k0b3b0i.k0iFa0a3a0a.k0a8aEa3f0a"
      "3b0a.k0a8a6aEa3h0a.k0a8a6a8e0d.m0a8a6c0bEa.p0a6eEd0a.m0b8a6dEa6aEb0b.l0b8a6a0a8a6aEa6aEa6aEa0a.l0c8a6dEa6aEa0a.n0a8a6cEa6bEa0a.m0a8a3b8a6cEa0a.n0a3e0a"
      "6a0a3a0a.m0a8a3e0bFa0a.n0a8a3cFa0a.a0a.p0b8a3aFa0a.t0c.e" },
    { 24, 26, 0, 0,
      ".e0c.t0a8a3b0b.s0a8a3c0c.q0b3e.r0a3aFa6a3a6a.r0a3aFa6a3a6a.r0a8a3d.s0a3d.r0a3a0b8a3a.r0aFa0e.d0b.k0a3b0b3b0d3a7a0a.j0a7a3g0e.k0d3h0a.j0a3d0b3f0a.k0a3a"
      "8a0f3b0b.l0a6a8b.d0c.l0a6aEc0a.c0c.l0a6aEa6aEb0c6aEb0a.k0a6dEa6aEc6aEb0a.k0c6bEa6aEa6aEc0a.k0a3b6eEa6aEa0a.l0a3c6cEa0a3c0a.k0a3eEa0a3d0a.l0a3cFa0b3aFa"
      "3b0a.m0a3bFa0a.a0aFb0a.o0c.c0b.d" },
    { 24, 28, 8, 0,
      ".j0d.a0d.o3d0a3d0a.n0a3g0a.n0a8a3e0b.n0a8a3c0a3c0a.o0d3d0a.p3g0a.p3g0a.j0a.e8a3f0a.i0a3a0a.d0c8a3b0a.j0a3a0k.l0a3f6aEb8a0a.k0a3g6bEb0a.k0a3f6bEc0a.l0d"
      "8a0c6aEb0a.o8a0a6cEb0a.m0a6eEa6aEb0a.l0a6aEa6aEa6aEa6aEb6a0a.l0a6bEa6f0a.l0a8a6c0f.m0a6c8a6a0c.o0a6a8a6c8a3a8a0a.m0a3a0a6b8a3d0a.m0a3a0b8a3d8a0a.n0bFa"
      "3d8a0a.p0aFa0a3a8a0b.r0a.a0b.t0c.q" },
    { 24, 27, 0, 0,
      ".l0e.s0a3c8a0c.b0b.m0a3c0a3b0b3a0a.l0a8a0a3d0a3c0a.l0a3i0a.m0a3h0a.m0a8a3h0a.m0a8a3g0a.k0b.a0b8a3f0a.j0a3b0a6b0b8a3b0b.k0a3a8a6bEa6b0c6b0a.j0a8a6bEa6a"
      "Eb6aEa6aEb0a.k0a6aEa6aEh0a.j0a3a6bEa6aEf6a0a.k0a7a0bEa6aEc6a0a8a0a.l0a3a0a6aEd6b0a.l0a8a0a6aEa6aEe0b.k0a8a6cEa6aEa6aEd0a.j0a8a6iEb0a.k0b8a6a.d6cEa0a.l"
      "0c.e0a6a0a.l0a8a6b.e6a0aEa0a.j0a8a3a6b.e6a8a3a0a.i0a8a3b8a0a.f3b0a.j0a3c0a.f3a0a.l0a8a0a7a.f0a.n0a.m" },
    { 24, 32, 8, 0,
      ".d0b.d0b.a0e.i0a3a0a.c0a3a0b3d0a.i0a3a0a.c0b3d8a0a.j0a3a0a.b0a3c0a3a0b.l0b.b0b3b0a8a0a.p0a3a6aFa3d0a.m0b3b6aFa3d8a0a.k0b3j0a.j0a8a0a3j0a.j0b3e0b3b8a0a"
      ".k0i3b0c.j0a3a0aFa0c6bEa6aEb0a.j0a3b0a3d6bEc0a.j0a8a3g6cEb0a.j0b3f6bEc0a.l0d8b6cEb0a.o0b6cEc0a.p0a6bEa6aEb0a.p0a6aEa6aEc0a.o0b6aEe0a.n0a6aEf0a.n0a6aEa"
      "6aEb6aEa6a0a.n0a6bEb6a0a6a0a.o0a6cEa6b0a6a0a.o0a6aEa6aEa6a0a8a0a.p0a6c8a0a3a0a.p0b8a3b8a0a.p0a8a3e0a.p0a3e0a.p0aFb3a8a0b.q0aFa0c.t0c.m" },
    { 24, 29, 8, 0,
      ".d0c.d0b.a0e.h0a3c0a.b0a3a0b3d0a.g0a3c0a.c0b3d8a0a.h0a3c0a.b0a3c0a3a0b.j0a3b0a.a0c3b0a8a0a.k0a3c0b3a6aFa3d0a.k0a3b0a3b6aFa3d8a0a.j0a3c8a3h0a.k0a3b8a3h"
      "0a.k0a3c8a3a0b3b8a0a.m0a3c8a0b3b0a.o0a3c6aEb6a0a.p0a3bEa6aEb0a.q0a6dEa8a0a.p0c6bEb0a.n0c6cEc0a.m0a6cEa6aEa6aEb0a.l0a6cEa6aEe0a.l0a6bEc6aEa6aEa6a0a.l0a"
      "6cEa6a8a6aEa6b0a.m0a6aEc6a8a6b0a.o0a6aEa6aEa8a0b.q0a6c3b0a.p0b8a3c8a0a.p0a3e0a.q0aFb8a0b.r0aFa0b.t0c.z.l" },
    { 24, 31, 8, 0,
      ".j0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0b.l0b.b0b3b0a8a0a.l0a3b.a0a3a6aFa3d0a.k0a3a0b3b6aFa3d8a0a.k0b3j0a.j0a8a0a3j0a.j0b3e0b3b8a0a.k0b3b0e3b0a.l0a3e"
      "0a6bEb6a0a.l0a3fEa6aEb0a.m0b3e6bEa0a.o0b3b8bEc0a.o0d6bEb0a.o0a6dEc0a.o0a6aEa6aEa6aEa6a0a.n0a6aEa6aEc6a0a.o0a6bEa6aEa6b0a.n0a6bEa0a8a6b0a.o0a6aEb8a0c.p"
      "0a6bEa6a0a.r0a6aEa6aEb0a.q0a6bEa6aEa0a.q0a6c3a8a0a.r0a8a3d0a.p0a8a3d8a0a.o0a3e0b.p0aFb8a0b.r0aFa0b.o" },
    { 24, 37, 8, -7,
      ".z.z.z.z.z0c.u0b8a.t0e.s0a3c0a.s0a3d0b.p0d3b6b0a.n0bFa0aFa0a3aFb0b.m3a0e3c0a3a0b.k0a3a0e3c0a3b0a.j0a3a0d3d0b8a0a.j0b3g0b.a0a.g0b.c0a3g0a.i0a3b0b.a0d3d"
      "0a.i0a3d0bEc0d.k0a3e6aEa6aEc0a.k0a3gEa6aEb0a.l0b3e6aEa6a0a.o0b3bEb6b0a.o0d6b0b.o0a6aEa6cEa0a.o0a6aEa6aEa6aEa6a.p0a6bEc6a0a.o0a6bEb6b0a.p0a6aEa6a0cEa.p"
      "0a6bEc0aEa.q0a6cEb0a6a.q0a6cEa8a0a.r0a6a8a3c0a.p0a8a3e0a.p0a3d8a0a.p0aFa8a3a8a0b.p0aFa0d.o" },
    { 24, 37, 0, -7,
      ".z.z.z.e0c.u8a0b.t0e.s0a3c0a.q0b3d0a.p0a6b3b0c.o0bFb3a0aFa0aFa.m0b3a0a3c0d.l0a3b0a3c0e.l0a8a0b3d0d.m0a.a0b3g.p0a3g.q0a3c0a3b.d0a.l0c6b0b.c0a3a0a.j0a6b"
      "Ea6cEa.c0aFa0a.i0a3a6aEe0a.c0a3a0a.h0a3c6aEe.d0a.g0b3b0b6aEd6a.k0a3c0a.a0a6bEc0a.k0a3cFa0b8a6cEb.k0a3bFa0a.b0a6cEb0a.j0aFa0b.c0a6bEa6aEb0a.p0a8a6bEa6a"
      "Eb0a.p0a8a6dEa0a.q0b8a6aEa6aEa0a.r0a6bEb0a.r0a6cEa0a.r0a6bEa6a0a.q0b8a6b0a.q0a8a3b8a6a0a.q0a3d8a0a.r0a3d8a0a.r0a8a3b7aFa0a.r0dFa0a.d" },
    { 24, 32, 0, 3,
      ".e0b.v0a3a0b.j0a.j0a3b0a3a0c.d0a3a0a.i0a8a3f.d0aFa0a.j0a3f.d0a3a0a.j0a3a0a3d.e0a.k0a3aFb0a3a0a.q0a8aFa6aFa3aFa.o0d3e.l0c3b6a0a3b0b8a3a.j0a3e6a0b3a0c3a"
      ".i0a3c0c6b0f.iFa0aFa0a.c0a6a0bFa0aFa0a.i0a.a0a.e6b0e.r0a6a0cEa0b.p0a6cEa6aEa0b.p0a6aEe0b.p0a6aEa6aEc0a.q0a6aEa6aEc0a.q0a6cEb0a.r0a6aEb6a0a.q0a6aEa6b0a"
      ".q0a8a6bEa6a0a.p0a3cEa6a0a.q0a8a3d8a0a.q0a8a3e0a.q0b3d0a.s0a8a3aFa0a.t0bFa0a.v0a.z.z.a" },
    { 24, 30, 8, 4,
      ".d0a.f0b.f0e.c0a3a0a.e3a8a0f8a3c0a.c0a3b0a.d3f0a3c8a0a.d0a3b0a.d0a3i0b.e0a3a0a.d3i0a.g0a3b0a.c3h8a0a.h0a3b0a.b3h0a.i0a3c0a8a3h0a.j0a3c0a3g8a0a.k0a3c0b"
      "3d0b.l0a3b6aEa6a8a0a3b0a.n0a6aEd6b0b.n0a6bEf0a.n0a6aEa6aEb6bEa0a.m0a6cEc0a6aEa3a0a.j0b6cEc6a0a3c0a.i0a6bEa6aEc0b.a0a3b0a.h0a6bEa6aEa6c0a.b0a3c0a.g0a6a"
      "Ea6c0c.d0a3b0a.h0a6aEa6a0c.e0a3c0a.g0a6cEa6a0a.f0aFa0aFa.h0a6cEa8a0a.f0a.a0a.i0a6a3d.q0a8a3d0a.p0a8a3d8a0a.p0a3d0b.p0aFb3a8a0a.r0aFa0c.t0a.z.q" },
    { 32, 29, -8, 1,
      ".z.a3a0a.w0a.f3b0a.u0b.f0b.u0b6a.f0a.s0c3c.z0b3d.z0a8a0a3c.z0aFa0aFa0b.z.a0e.f0a.u0a3c0a3d0c.u0d3eEb0a.w0b3fEa0a.x0a8a3dEa0a.u0a.c0b8a3bEa0a.t0b.d0b6b"
      "Eb0a.r0a3a0a.c0a6cEc0a.q0aFa3b.b0a6cEa6aEb0a.r0bFa.a0a6aEa6aEa6aEc0a.t0a.a0a6bEc6b0a.v0a6bEc6a0b.w0a6aEa6aEa6a0a6a.x0a6bEb0b6a.y0a6bEa6aEa0aEa.x0b6bEa"
      "6a1a0a.z0a6a3d0a.y0a1a3c1a0a.x0a1a3d0a.x0aFa3c1a0a.y0aFa0d.d" },
    { 32, 31, 0, 0,
      ".g0c.a0b.y0a3c0b3a0a.y0a8a3b0b3a0a.y0a8a3c0c.y0a3a0a3b0c.x0a8a0a3a0aFa6a0b.w8a3h0c.s0a3j0b.s0a3i0a8a0a.s0a3e0cFa0aFa0a.r0b8a3c0g.r0a6dEa6a3e0a.s0a6a0a"
      "3b6a0aEa0d.s0a6bEa0a3c0b.v0a6aEa6a0a3e0c.s0a6bEa6a0a3g0a.r0a6aEa6aEa0d3d0a.r0a6bEa6aEa0a.b0aFa7aFa0a.r0a8a6bEb0b.b0c.s0a8a6cEb0a.y0a8a6aEa6aEb0a.y0a6a"
      "0aEc0a.y0b6bEb0a.x0a6bEa6aEb0a.w0a8aEb6aEa6a0a.w0a3c8a6b0a.x0a8a3d0a.z0a3d8a0a.z0a8a3c0a.z.b0a8a3aFa0a.z.b0bFa0a.s" },
    { 24, 32, 0, 0,
      ".f0b.l0c.g0a3a0b.a0e.a0d3a0a.g0a3a8a3a0a8a3d0a3b8a3a0a.h0a3n0a.i0a3k0b.k0a3j0a.l0a3i0a.m0a8a3h0a.n0a3h0a.n0a3h0a.n0a8a3f0a.p0a8a3e0a.p0h.p0a6bEa6aEb6a"
      "0a.n0a6bEa6aEd0a.n0a6cEe3a0a.m0a8a6aEd8aEa3a0a.m0a6cEc8a6a3b0a.l0b6aEd6a8a3b0a.l0b6bEc0b3b0a.l0a6bEa6aEc0a3b0a.l0a6aEa6aEb6aEa0c.m0a6bEb6aEa6aEa0a.n0a"
      "6aEd6aEa6a0a.n0a6cEa6cEa0a.n0a6bEb6d0a.o0a6bEb8a3b0a.o0a6d3b8a0a.o0a8a3c0a.q0a3f0a.p0a3e8a0a.p0a3a8a.l" },
    { 24, 32, 0, 0,
      ".s0c.h0c.b0e.a0b3b0a.h0a3a0c8a3d0a8a3b0a.i0a3b8a0a3i0a.i0a3k0b.k0a3j0a.m0a3i0a.m0a3i0a.m0a3i0a.n0a3h0a.n0a8a3g0a.o0a8a3e0a.p0h.o0a8a6aEa6aEa6aEa0a.o0a"
      "3a6bEa6aEa6b0a.m0a3b6cEc6a0a.m0a3b8a6aEa6aEa6a8a0a.l0a3c0a6bEc0a.m0a3c0a6aEa6aEa6b0a.l0a3b0b6bEc6aEa0a.k0a3b0a8a6aEa6aEa6aEa6a0a.l0c6cEc6a3a0a.m0a8a6b"
      "Ea6aEb6a0a.n0a8a6eEa6a0a.n0a8a6dEa6b0a.n0a8a6cEa6aEa6a0a.n0a3c6d0a.o0a3b8b6c0a.r0a8a3b8a0a.r0a3d8a0a.p0a8a3e0a.q0d3b0a.e" },
    { 24, 32, 0, 0,
      ".f0b.l0c.g0a8a0b.a0e.a0d3a0a.g0a3a8a3a0a8a3a8a3b0a8a3a8a3a0a.h0a8a3a8a3b8a3g8a0a.i0a8a3j0b.k0a8a3i0a.l0a3a8a3g0a.m0a8a3a8a3a8a3d0a.n0a8a3a8a3e0a.n0a3a"
      "8a3f0a.n0a8a3a8a3c8a0a.p0a8a3a8a3a8a3a0a.p0h.p0a8a6f0a.n0a8a6cEa6aEa6a0a.n0a6cEa6aEa6aEa3a0a.m0a8a6cEb8aEa3a0a.m0a6cEb6a8a6a3b0a.l0b6aEa6aEb6a8a3b0a.l"
      "0b6bEb6a0b3b0a.l0a8a6aEa6aEb6a0a3b0a.l0a6cEb6b0c.m0a8a6bEa6aEa6b0a.n0a6bEa6aEa6aEa6a0a.n0a8a6bEa6d0a.n0a6a8a6bEa6c0a.o0a6d8a3b0a.o0a8b6b3b8a0a.o0a8a3c"
      "0a.q0a3f0a.p0a3e8a0a.p0a3a8a.l" },
    { 24, 32, 0, 0,
      ".s0c.h0c.b0e.a0b3b0a.h0a3a0c8b3a8a3a0a8b3a0a.i0a8a3a8a0a8a3a8a3a8a3a8a3a8a0a.i0a8b3a8a3a8a3c8a3a0b.k0a8b3a8a3e8a0a.m0a8b3a8a3e0a.m0a8a3a8a3e8a0a.m0a8b"
      "3a8a3e0a.n0a8b3a8a3a8a3a8a0a.n0a8a3a8a3a8a3a8a3a0a.o0a8c3a8a3a0a.p0h.o0a8a0a8b6a8a6a0a.o0a3a8a0a6a8a6b8a0a.m0a3b0a8b6b8a6a0a.m0a3b8a0a6a8a6b8a0a.l0a3c"
      "0a8b6c0a.m0a3c0b6c8a6a0a.l0a3b0b8b6c8a6a0a.k0a3b0a8b6a8a6c8a0a.l0c8a6a8a6c8a3a0a.m0a8a0a8a6a8a6c0a.n0b8a6a8a6c8a0a.n0a8a0a8a6e0a.n0b8a0a8a6a8a6a8a0a.n"
      "0a8a3a8a6a8a6a8a0a.o0a3a8c6a8a6a0a.r0a8a3a8b0a.r0a3a8a3b8a0a.p0a8b3a8a3b0a.q0d3b0a.e" },
    { 24, 32, 0, 0,
      ".f0b.l0c.g0a8a0b.a0e.a0d8a0a.g0a8c0a8e0a8d0a.h0a8c3a8c3a8a3a8d0a.i0a8c3a8a3a8a3a8a3a8a0b.k0a8a3a8a3a8a3a8a3a8b0a.l0a8b3a8a3a8a3a8a3a0a.m0a8e3a8a3a8a0a"
      ".n0a8c3a8a3a8a3a0a.n0a8d3a8a3a8a0a.n0a8e3a8a0a.p0a8f0a.p0h.p0c8a0a8a0a8a0a.n0c8a0a8a0a8b0a.n0b8a0a8a0a8a6a8a3a0a.m0c8a6a8b0a8a3a0a.m0b8a0a8b6a8a0a8a3a"
      "0a.l0c8a6a8b0a8a3a8a0a.l0d8b6a0b8a3a0a.l0c8a6a8c0a3a8a0a.l0d8b6a8a0c.m0c8b6a8a0a8a0a.n0b8a0a6a8a6a8a0b.n0c8b6b0a6a0a.n0b8a0a8a0a8a6a0b.o0d6a8a3a8a0a.o"
      "0a8b6b8c0a.o0a8b3a8a0a.q0a8b3a8b3a0a.p0a8a3a8a3a8b0a.p0a8b.l" },
    { 16, 37, 0, 0,
      ".f0b.nFa3a0a.m8a3b0a.j0c3b0a.jFa3a0d.j8a3b0a3b0c.a0a.e0a3b0a6a0a3b0b3a0a.d0a3b0aFa3e0a3a.d0a3b0a3a0a3d0b.d0a3b0b8a3b0a3a0a.e0a3b0b3b0b3a0a.e0a3b0a3a0c"
      "3a0b.e0a3b0a3e0a.f0a3b0a8a3c0a.g0a3c0d.i0a3b6aEa6b0a.h0a3a6aEd0a.h0a3a6bEc0a.h0a6bEa6aEb0a.h0b6bEc0a.i0b6bEb0a.i0a6bEd0a.h0a6cEc0a.h0a6bEd0a.h0a6cEc0b"
      ".g0a6bEa6aEb6a3a0a.f0a6cEc3b0a.f0a6bEa6aEa6a3b0a.g0a6bEa6aEa3a0a.h0a6cEa6a0a.j0a6d0a.k0a6a3b0b.j0a8a3b8a0a.j8a3c0a.j0a3c0a.j0a7a8a3a0a.j0aFa0c.e" },
    { 16, 37, 0, 0,
      ".l0d.k0a3bFa0a.k0a3aFa0a.j0d8a.i0b3a0a3b0a.d0e3b0a3bFa0a.c0a3a0b3b0a6a0a3a0b.c0a3a0a3eFa0a3a0a.d0c3a8a3b0a3a8a3a0a.f0a3a0a3c0b3b0a.e0a8a0b8a3a0b3b0a.e"
      "0b3a0c3a0a3b0a.f0a8a3c0a3c0a.g0a8a3b0a3c0a.h0d3c0a.h0a8b6b3b0a.h0a8a6a8aEa6a3a0a.h0a8b6bEb0a.h0a8a6bEb6a0a.h0a6e0a.i0a8a6bEa6a0b.h0a6dEb0a.f0c8a6bEc0a"
      ".e0a8b0a6dEb0a.d0a8b6a8a6cEa6aEa0a.c0a8a3a6a8a6eEb0a.c0a3c6eEa6a0a.d0a3c6a8a6bEa6b0a.d0a8a3a0a.a0a6cEa0a.f0aFa0a.a0a6bEa6a0a.g0a.a0a8a6aEa6a0a.i0a8a3b"
      "6aEa0a.i0a8a3c6a0a.j0a3c8a0a.k0a8a3aFb0a.k0cFa0a.n0a.f" },
    { 24, 18, 0, 0,
      ".a0e.c0b.m0aFa3d0c8a3a0a.l0a3d0a3a8a0c8a0b.k0bFa0c3g0a.l0bFa3a0a3a6aFa0a3c0a.l0a8a3dFa3d0a.m0a3b8a3b0a3a0a3a0b.l0a3b0a8a3d0aEa3a0a.k0a3c0a8a3b0a6b3a0a"
      ".l0a3b0e6a8a3a0a.l0a3eEa0aEc0d.j0a3d0bEb6a8a3b8a0a.j0e6aEc3d0a.k0a8a6bEa6aEb8a3c0a.k0a6dEa6c8a3b0a.l0a6f0cFa0a.m0a6c0b.c0a.o0c.i" },
    { 24, 16, 0, 0,
      ".f0k.l0a6aEg8a3b0a.j0d6bEa6aEa6a3c8a0a.h0b8a3b0b6aEa6a8a3d0a.g0a8a3f0bEb8a3c0a.h0a8a0a8a3d0a6aEa0cFa0a.h0b3g0a6aEa.b0a.h0a3a6aFa3a0a3d0aEc.i0a3a0a8a3b"
      "6aFa0a3b0a6aEb.h0a3a0a8a3f0a3a0a6b8a0a.g0aFa3a8a0a3d0c3aEa6aEa3a0a.g0d8a3a0b8a3c6aEa6a3a0a.j0d3d6d3a0a.k7a3f0a6a8a3b0a.k0bFa3b0b.a0a3c0a.m0c.d0aFa0a.g" },
    { 24, 21, 0, 3,
      ".k0d.a0b.p0a8a3c0a3b0a.p0b8a3e0b.p0aFa3c0a3b0a.n0a6aFa3a0a8aFa3c0a.j0d8a3bFa6aFa3a8a3b0a.g0b3b0a8a3g0b3a0a.f0a3cEa0b3f0a.b0a.f0a3d6a0a8a0a3c0c.h0a3d0h"
      "Eb0a.h0a3bFa0c8b6a8a6aEa6aEa3a0a.g0aFa3a0a.a0b8a6eEa3b0a.h0b.c0a6dEa0a3c0a.m0a6c0c3c0a.n0c.b0a3c0a.s0a3c0a.s0a3c0a.s0a3c0a.r0aFa3c0a.s0a3aFa3a0a.t0c.d" },
    { 16, 27, 0, 5,
      "0a3c0a.a0c.a0a8a3c0a.a0a8a3j8a0a.b0b3a0a3a0a3a0a3a0a3a0b.d0a3aFa6aFa3aFa6aFa3a0a.e0a3aFa6aFa3aFa6aFa3a0a.e0a8a3h0a.f0a3b0b8a3c0a.f0a3b0c3b0a.g0a8a0a3c"
      "0a3a0a.h0h.g0a8a0aFa0aFa0a6a0a.e0a3a6aEa0eEa0b.c0a3c6aEc6aEb3b0a.b0a3cEa0aEe3c0a.a0a3b8a0a6aEa6aEb0a3c0a.a0a3c0b6a0a6b0b3c0a.a0a7a3bFa6cEa0a.a0a3b0a.a"
      "0a3aFa3a0a6a0a6b0bFa3b0a.b0cEa6a0a6aEa0a.a0a3b0a.b0a6cEa6aEa6b0a.a0a7a0a.b0a6bEe6a0a.b0a.c0a6aEa6aEa6aEa6a0a.g0a6bEb0a.j0a3d0a.i0a3aFb3a8a0a.i0a3aFa3a"
      "8a0a.k0d.j" },
    { 24, 18, 0, 6,
      ".m0i.j0eEa3h0a.h0a8a3a0a8a3a0aEa3fFa0a.f0b3g0d7a0c.f0a8a3f0c.c0a.h0a3c8a0a3a0a3a0b.n0d3aFa6a3c0a.n0a8a3bFa3e0a.m0a8a3f0a8a0a.n0a8a3d8a0c.o0dFa0a7a0a.m"
      "0a.a0a8a3f.m0a8a0b8a3e0a.l0a8a3b0a7a6a0b8a0a.m0a8a3a6b0a6a8a6aEa0a.n0a8a3a6a0a6aEb6a0a.p0b6d0b.r0e.l" },
    { 24, 16, 0, 0,
      ".m0d.s0a8a3b6a0d.o0e6cEa0a.m0b8a3b0b6cEa0a.k0a8a3f0e.j0a3e0a3a0a3c0a.j0a8a3f0a6b0a3b0a.i0a3d0a3aFa6a8a0b3b0a.h0b3b0aFa6a3c0c3b0a.g0a8a0a8a0a8a3f0aFa0a"
      "7a0a.f0a8a3a0d8a3c0a8a0c.a0a.f0a3b0a6a8b0b3b0b.k0a3b0a6a8a3a0e.l0a8a3b8a6a0a3d0a.m0a8aFa0a6b0a7a0b.oFa0d.a0a.j" },
    { 24, 21, 0, 3,
      ".i0d.p0d3d0a.m0b8a3c0a3a0b.m0a3a0a3dFa6a0a.m0a8a3b0a8a0a3aFa6a.m0a8a3cFa6aFa3c0d.i0a8a0b8a3g0a6aEa0b.h0a.b0a3f0bEa3c0a.k0b8a3b0a8a0a6a3d0a.i0a6b0h8a3c"
      "0a.g0a6aEa6aEa6c0aEa0a6a0aFa3b0a.g0a3bEa6c0a6b0b.a0a3aFa0a.g0a3c0a6a0a6bEa0a.c0b.h0a3c0c6c0a.m0a3c0a.b0c.n0a3c0a.s0a3b8a0a.s8a3c0a.s0a3cFa0a.r0a3aFa3a"
      "0a.t0c.q" },
    { 16, 27, 0, 5,
      ".a0a3c0a.a0c.a0a8a3c.b0a8a3j8a0a.b0b3a0a3a0a3a0a3a0a3a0b.d0a3aFa6aFa3aFa6aFa3a0a.e0a3aFa6aFa3aFa6aFa3a0a.e0a8a3h0a.f0a3b0b8a3c0a.f0a3b0c3b0a.g0a8a0a3c"
      "0a3a0a.h0h.g0a8a0aFa0aFa0a6a0a.f0b6a0eEc0a.c0a3b6aEb6bEa6aEa3b0a.a0a3cEe0aEa3c0a.a0a3c0aEd6a0a8a3b0b3c0b6bEa6a0b3c0b3b0a.a0b6bEaFa3b7a0a.a0a3bFa0b8a6c"
      "0a3aFa3a0a.a0a3b0a.a0a6e0c.b0a7a0a.a0a6fEb0a.c0a.b0a6c0a6aEa6aEa0a.g0d6bEb0a.j0a6aEc0a.j0a3d0a.j0a8a3aFb3a0a.j0a8a3aFa3a0a.k0d.b" },
    { 24, 29, 0, 3,
      ".e0e.a0b.p0a3d0b3a0a.p0a8a3d0b.q0b3a0a3c0a.q0a8a0a3b0b.p0a3dFa6a3a0a.c0b.i0a8a3dFa6a3b0a.a0a7a0a.i0a3j0a3b0b.h0a3j8a3a0aFa0a.i0a8a3b0b3c8a3a0d.i0b3b0d"
      "8a3c0b.k0a6bEb3d0b7a0a.k0a6aEa6a8a3b0b.a0a7a0a.k0a6bEa8b0b.b0a7a0a.k0a6c0d.b0a7a0a.k0a6b0b6b0b.a0a7a0a.l0a6c0aEc0b7a0a.l0a6fEb0a7a0a.m0a6b0a6aEc0a7a0a"
      ".n0c6bEb0a7a0a.o0a6bEa6aEa0a7a0a.n0a6dEb0a7a0a.n0a6b8a3bEa0a7a0a.p0a3eFa7a0a.p0a8a3b8a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 27, 0, 5,
      ".z.d0e.a0b.p0a3d0a3a0b.p0a8a3f0a.q0a8a0a3b0b.p0a3dFa6a3a0a.b0b.j0a8a3dFa6a3b0a.a7a0a.j0a3j0a3a0b.i0a3i8a3a0aFa0a.j0a8a3b0b3a8b3b0c.j0b3b0c3d0b.k0a6a0b"
      "6a3d0b7a0a.k0a6aEa6aEa6a3a0b.a0a7a0a.l0a6aEa6b0e7a0a.l0a6cEa6aEc0a7a0a.m0a6cEa6aEa6aEa0b.m0a6fEb0b.n0a6b0b6bEa0b.n0a6a0a6cEb7a0a.o0a6cEb0a7a0a.o0b8a3b"
      "Ea0a7a0a.p0a3eFa7a0a.p0a8a3b8a0aFa0a.q0g.r0a7d0a.s0d.u0b.d" },
    { 24, 29, 0, 3,
      ".k0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0b.p0b3b0a8a0a.k0b.c0a3a6aFa3d0a.j0a7a0a.a0a3b6aFa3d8a0a.h0b3b0a3j0a.h0aFa0a3a8a3j0a.h0d3a8a3c0b3b8a0a.j0b3c8a"
      "0d3b0b.j0a7a0b3dEd0a.k0a7a0a.a0b3b6bEb0a.k0a7a0a.b0b8a6aEc0a.k0a7a0a.b0d6aEb0a.k0a7a0a.a0b6b0b6aEa0a.k0a7a0b6c0a6bEa0a.l0a7a0a6cEa6bEa6a0a.l0a7a0a6bEa"
      "6a0aEa6a0a.m0a7a0a6cEa0c.n0a7a0a6bEa6aEa0a.o0a7a0a6cEc0a.n0a7a0a6a3b8aEb0a.m0a7aFa3e0a.o0aFa0a8a3b8a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 27, 0, 5,
      ".z.h0b.a0e.o0b3a0a3d0a.n0a3f8a0a.o0b3b0a8a0a.l0b.b0a3a6aFa3d0a.k0a7a.a0a3b6aFa3d8a0a.i0b3a0a3j0a.i0aFa0a3a8a3i0a.i0c3b8b3a0b3b8a0a.k0b3d0c3b0b.k0a7a0b"
      "3dEa0bEa0a.k0a7a0a.a0b3aEa6aEc0a.k0a7a0e6aEc0a.l0a7a0a6fEb0a.l0b6bEa6cEb0a.m0b6cEa6aEa6aEa0a.m0b6bEa0b6aEa0a.n0a7a6cEb0a6a0a.n0a7a0a6aEa6aEa6a0a.o0a7a"
      "0a6a3b8a0b.n0a7aFa3e0a.o0aFa0a8a3b8a0a.p0g.q0a7d0a.s0d.u0b.r" },
    { 24, 30, 0, 2,
      ".n0d.s0a3b0a8a0a.p0b3c0b.p0a3d0c.p6aFa3b0a8a3a0a.o0a6aFa3f0a.l0b3i0a.c0a.g0b3j0a.b0aFa0a.f0b3i8a0d3b.g0e3d8a0a6a3e.h0aFa3c0e3c0a3b.a0g6bEa6dEa6aEa3b0a"
      ".a0cFa3f6aEa6aEa6aEe8a0a.e0a3g6cEf0a.f0aFa3a0e8a6aEf0b.g0b.e0a6bEe0a.o0a6aEa6aEc6a0a.o0a6bEd0a.o0a6bEa6aEc0a.o0a6cEd0a.n0a6aEa6aEe6a0a.l0a6aEa6aEa6aEa"
      "6aEc0a.l0a6bEc6cEb0a.k0a6bEa6aEa6dEc0a.j0a6aEa6aEa6dEa6aEc0b.g0a6cEa6g0a6aEb8a0a.e0b6f8a.b0b8a3e0a.c0a3a8b6c8a0a.b0a7aFa3e8a0a.b0a7a3g0a.b0aFa0a3c8a0b"
      ".c0aFa0a3e8a0a.m" },
    { 24, 30, 0, 2,
      ".g0e.r0a8a0a8a3b0a.p0c8a3b0a.p0a8a3d0a.p0a8a6aFa3b0a3a0a.n0b3a6aFa3d0a.l0c3i0a.k0c3i0a.k0a8a3c0b3e0a.l0f3d0b.lFa0aFa0b3b0cEa0a.n0e6aEa6aEb0a.p0a6cEc0a"
      ".q0a6a3bEa0aEa0a.l0e3d0aEa0a.k0aFa3g0a6aEa0a.l0a3e0cEb0a.l0aFa0d6cEc0a.l0a.c0a6bEa6aEb0a.o0a6bEa6aEd0a.m0a6bEa6aEa6aEa6aEa0a.m0a6aEa6aEa6aEa6aEb0a.l0a"
      "6cEc6aEa6aEb0a.k0a6bEa6aEa6aEa6aEa6aEb0a.j0a6aEa6cEa6eEb0a.h0a6cEa6e0a3d8a0a.f0b6h0b8a3e0a.d0a3a8b6e.a0a7aFa3e8a0a.c0a7a3g0a.a0a.a0a3c8a0b.d0aFa0a3e8a"
      "0a.m" },
    { 32, 28, -8, 4,
      ".l0c.a0c.x0a8a3a0b8a3b0a.w0a8a0b8a3b0a.w0a3f0b.v0aFa3a6aFa3b0b.w6aFa3a6aFa3c0a.v0a3i0a.t0a8a0a3h0a.t0b3c0c3c0a.u0f3c8a0a.p0fFa0aFa0a3a0g.l0b3g0c6bEb6a"
      "3c0b.i0a3j6cEd3e0a.h0aFa3a8a7a0g8aEd6a0b3c0a.i0d.g0aEb6aEb6b0a3c0a.t0b8a6bEa6b0a3b0a.v0b8a6b0a3c0a.v0a6cEa0a7a3b0a.u0a6bEd0bFa0a.t0a6bEc6aEb0b.t0a6bEa"
      "6aEa6aEa6aEa0aEa0b.r0a6cEc6aEa6cEa6a0b.p0a6bEa6aEa6eEa6aEa3a8a0a.o0a6cEa6aEa6c0b8a3c0a.o0a6g.b0a8a3d0a.m0c8a3b8a0a.c0aFa7a3c0a.m0a7b3f0a.b0aFa3b8a0a.n"
      "0aFa0a3e8a0a.m" },
    { 24, 30, 0, 2,
      ".f0c.a0c.p0a3b8a0b3a8a0a.p0a3b8a0b8a0a.p0b3f0a.p0b3bFa6a3aFa0a.o0a3cFa6a3aFa6a.i0b.c0a3i0a.g0a3aFa0a.b0a3h0a8a0a.f0a3b0a.b0a3c0c3c0b.f0a3bFa.b0a8a3c0f"
      ".g0a3b0h3a0aFa0aFa0b.f0a3e6bEb6aEa6bEb6a0e.c0a3d6aEa6aEf6a3f0a.c0b3c6bEg0a3f0a.d0c6cEf0e3b0a.g0a6bEf0a.d0aFa0a.h0a6dEa6a0a.f0a.i0a6bEc6a0a.p0a6bEd0a.p"
      "0a6cEd0a.n0a8a6dEa6aEb0a.m0a8a6eEa6aEb0a.l0a8a6dEa6aEc0a.i0e8a6bEa6cEc0a.g0a8a3a8c6dEa6aEa6aEb0b.f0a3c6gEa6aEc6a0a.f0a8a3c8a6a.b6eEc0a.g0a3c7a3a0a.b0a"
      "8a3e8a0a.g0a8a3aFa8a0a.b0a3gFa0a.n0a8a3d8a3aFa0a.a" },
    { 24, 30, 0, 2,
      ".k0e.r0a3b8a0a8a0a.r0a3b8a0c.r0a3d8a0a.p0a3a0a3bFa6a8a0a.o0a3dFa6a3a0b.m0a3i0c.k0a3i0c.k0a3a0f3c8a0a.k0b3cFa0f.k0b6a3bFa3a0cFa0aFa.j0b6aEb3a0f.l0a6cEa"
      "0a6aEa0a.o0a6bEb0aEc0a.n0a6aEa6aEa0aEc3a0a.m0bEb0aEd3a0a.n0a3a0b6aEa6a0aFa0a.n0c6bEa0c.o0a6cEc0a.o0a6cEa6aEb0a.n0a8a6dEa6aEb0a.m0a6fEd0a.k0a8a6b8a6bEa"
      "6aEc0a.h0d6b8a6dEa6aEb0a.g0a8a3a6c8a6a8a6dEc0a.g0a3b6iEa6aEc0a.f0a8a3c8a0a.b6fEb0a.g0a3c7a3a0a.b0a8a3d8a3a0a.g0a8a3a7a3a0a.b0a3fFb0a.n0a8a3d8a3aFa0a.b" },
    { 32, 27, 0, 5,
      ".m0d.z.a0a8a0a3b0a.z.a0b3c0b.y0c3d0a.x0a3a8a0a3bFa6a.w0a3fFa6a0a.v0a3i0b.t0a3j0b.s0a8a3i0b.s6a0a8a3d0e.q0c3a0e3cFa0d.m0b3bEa6aEa6aEa6aEa6aEa8b3d0f.f0a"
      "3c6a8aEa6cEc3lFa.f0a3c8a6dEa6aEa0f3g0a.g0d6a0a6aEa6b8a0a.e0e3aFa0a.j0b6dEa0a.k0b.j0b8a6cEa6a0a.w0a8a6eEb0a.u0a6hEb0a.q0c8a6a8a6eEa6aEb0a.n0b8c6a8a6a8a"
      "6eEc0a.m0a8a3a8a6b8a6a8a6gEb0a.m0a3b6lEb0a.n0a8a3c8a0a.a6fEa6aEa0a.o0a3c7a3a0a.b0a8a3d8a3a0a.o0a8a3a7a3a0a.b0a3fFb0a.v0a8a3d8a3aFa0a.j" },
    { 24, 32, 0, 0,
      ".m0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0e.l0c3b0a8a0c3b0a.j0b3a6aFa3d0b3b0a.i0b3b6aFa3d8a0a3b0a.h0b3j0a3b0a.g0a8a0a3j0a3b0a.g0b3e0b3b8a0b3a0a.i0h3b0b"
      "3b0a.j0aFa0c8b6b8a3b0a.l0c6bEa6aEb0b.m0a6c8a6aEc0a.m0a6c8a0a8a3b0a.n0b6a0b3d0a.m0a3i0a.l0aFa3g0b.n0bFa0e6a0a.n0a6eEa6aEb0a.l0a6cEa6aEe6a0a.k0a6bEa6aEa"
      "6aEe0a.k0a6cEh6a0a.j0a6bEc6aEa6aEd0a.j0a6cEa6cEe0b.j0a6aEa6aEa6cEa6aEc8a0a.i0a6bEa6aEa6aEa6aEa6aEb3a8a0a.i0a3c6gEa3b0a.h0a3d8a0a.b0b8a3c0a.h0aFa3b8a0a"
      ".c0a3d8a0a.h0a7aFa0b.d0a7a3b8a0a.j0b.g0aFa0b.c" },
    { 24, 31, 0, 1,
      ".j0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0b.o0c3b0a8a0b.n0b3a6aFa3d0a.m0b3b6aFa3d8a0a.k0b3j0a.j0a8a0a3j0a.j0b3e0b3b8a0b.k0h3b0bEa0c.f0b3a0aFa0c6dEb3d0b"
      ".c0a3f0a8aEa6bEb3g0a.a0a3c0c6aEg6a0c3d0b3b0a.c0aEg0c.a0a3bFa0b7a0a.d0a6aEb6aEb6c0a.a0aFa0b.b0b.e0b6eEa6a0a.b0a.l0a6bEa6aEc0a.o0a6cEa6aEc0a.m0a6cEa6aEd"
      "6a0a.l0a6bEa6aEf0a.k0a6bEa6aEa6aEa6aEc6a0c.h0a6cEa6aEa6cEe8a0a.g0a6bEc6cEa6aEa6aEb3a0a.g0a6aEa6aEa6aEa6aEa6aEa6aEa6a3b0a.h0a6aEa6f.a0a3a8a3b0a.h0a6b3b"
      "0a.d0a3d0a.h0a3d0a.d0a3a7b8a.i0a3c8a0a.e0a7a0a.j0aFa3a8a0a.g0a.k0a7aFa0a.l" },
    { 24, 32, 0, 0,
      ".e0e.a0b.p0a3d0b3a0a.k0c.b0a8a3d0b.j0a3c0a.b0b3a0a3c0a.i0a3d0a.b0a8a0a3b0b.i0a3aFa0a7a0a.a0a3dFa6a3a0a.h0a3a0c.a0a8a3dFa6a3b0b.f0a3c0a.a0a3j0f.b0a3b0c"
      "3j0a8a0a3c0a.a0a3c0c8a3b0b3e0b3d.b0a3d0b3b0jFa8aFa.b0a3e6bEa6a0dFa0a.c0c.c0a3e6bEd6a0a.k0b3c6aEg0a.l0b6bEg0a.n0a6bEf0a.n0a6dEb6a0a.o0a6cEe0a.m0a6eEe0a"
      ".l0a6bEa6aEb6aEc0a.l0a6cEb6aEa6aEc0a.j0a6cEd6aEa6aEb0a.j0a6bEa6aEb6cEc0a.i0b6cEb6aEa6aEa6aEb0a.h0a8a6aEa6aEb6aEa6cEb0a.h0a8a3a6bEb6gEa0a.h0a3b6aEa6f3c"
      "0a.i0a3c8a0b.b0a8a3d0a.h0a8a3d0a.c0a8a3bFa0a.i0a8a3b7a0a.d0bFa7a0a.j0bFa0a.g0b.m0a.p" },
    { 32, 30, 0, 2,
      ".j0e.a0b.x0a3d0b3a0a.x0a8a3d0b.y0b3a0a3c0a.y0a8a0a3b0b.x0a3dFa6a3a0a.v0a8a3dFa6a3b0b.t0a3j0c.r0a3j0a8a0a.o0d3d0b3e0b.n0a6a3b0b3c0i.m0a6c8b0jFa0e.k0a6a"
      "8a6cEc3kFa0a.k0b6aEa6a8aEa3l0a.m0b6aEa6a8a0i3cFa0a.k0b6cEb0b.g0d.k0a8a6cEe0a.s0b6fEa6aEc0a.p0b6e8a6cEd6a0a.n0a8a6c8a6a8a6cEa6aEd0a.m0a8a3a6b8a6a8a6eEe"
      "6a0a.l0a3c6hEa6aEa6aEc0a.l0a3c8a0b6fEa6aEa6aEb6a0a.k0a8a3c0a.d6hEb0a.l0a8a3b0a.i0a8a3a6aEa0a.m0aFa7a0a.i0a3c8a0a.mFa7a0a.j0a3d0a.n0a.k0a8a3c0a.z.a0a8a"
      "3aFa7a0a.z.a0cFa0a.i" },
    { 24, 34, 0, 0,
      ".f0d.g0e.g0a3aFa0a3a0a.a0c.a0a8a3c0a.g0a3a0a3k8a0a.h0a3aFa0a3i0b.i0a3b0a3a0a3a0a3a0a3a0a3a0a.j0d3aFa6aFa3aFa6aFa3a0a.j0a3a0b3i0a.j0a3b0b3b0b8a3c0a.j0a"
      "3b0b3b0c3b0a.l0a3b0a8a0a3c0a3a0a.l0a3c0h.m0a3b8a0aFa0aFa0a6a0a.m0b6aEa6a0c6aEa6a0a.m0a6aEh0b.k0a6aEg6aEa3b0a.j0a6aEg6b3c0a.i0a6aEg6a0a3d0a.h0a6cEc6b0a"
      ".a0a8a3b0a.i0b6bEd0a.a0a7a3c0a.h0a6bEa6aEc0a.b0b3b0a.h0a6cEd6a0a.b0a7aFa0a.h0a6bEa6aEe0a.b0b.h0a6bEa6aEf6a0a.k0a6cEa6aEf0a.k0a6bEa6aEa6aEa6aEc6a0a.j0a"
      "6cEa6aEa6aEa6bEb0a.j0a6bEa6aEa6aEa6b3a6aEa0a.j0a6aEa6f3c8a0a.j0a6bEa8a6a.b0a3e0a.i0a6a3c0a.b0a8a3a8a3aFa7a0a.g0a3e0a.c0eFa0a.g0aFa3c8a0a.h0a.h0a7aFa8a"
      "0b.s0d.m" },
    { 32, 29, 0, 2,
      ".h0d.g0e.p0a3c0a.a0c.a0a8a3c0a.q0a8a3j8a0a.r0b3i0b.t0a3a0a3a0a3a0a3a0a3a0a.u0a3aFa6aFa3aFa6aFa3a0a.u0a8a3h0a.v0a3b0b8a3c0g.p0a3b0c3b0b3f0a.o0a8a0a3c0a"
      "3a0a6a3c0a3c0a.n0h6aEa3b0cFa0aFa0a.l0a6aEa0aFa0aFa0a6aEb0b.c0a.a0a.m0a6bEa0c6aEb0a.u0a3cEf0a.u0a3c6aEe0a.u0a3c6aEe6a0a.t0a3c0a6bEa6bEa6a0a.t0a3b0a6aEf"
      "0a.t0a3b0a6bEe6a0a.r0a6a8a3b0b6aEe0a.r0a6a0a3b7a0aEa6aEc6aEa0a.q0a6a0aFa0c6aEa6aEa6aEa6a0a.q0a6b0bEa6aEa6b0a8a3aEb0a.o0a6bEa8a6c.c0a3c8a0a.o0a6a3c0a.e"
      "0a3e0a.m0a3e0a.e0a8a3a8a3aFa7a0a.l0aFa3c8a0a.f0eFa0a.l0a7aFa8a0b.l0a.n0c.t" },
    { 24, 32, 8, 0,
      ".m0b.a0e.o0a3a0b3d0a.o0b3d8a0a.o0a3c0a3a0f.k0c3b0a8a0cFa3a0b.i0b3a6aFa3d0b3c0a.g0c3b6aFa3d8a0a3c0a.f0c3j0b3a0a.g0a8a0a3j0a3b0a.d0a.b0b3e0b3b8a0a3c0a.c"
      "0aFa0b.a0h3b0b3b0a.d0a3c0a.a0aFa0hEa3a0a.e0a3bFa0d6cEa6aEd0a.f0a3a7a0a3f6bEa6aEc0a.g0a3i6bEb0b.i0c3e6bEb0a.n0g6a0a.n0a6eEb0a.n0a6aEa6aEd0a.n0a6cEd6a0a"
      ".n0a6bEa6aEa6a0b.n0a6bEa6aEa6a0a.p0a6cEb0a.r0a6aEa6aEa0a.r0a6bEb0a.r0a6c3a0a.r0a8b3c0a.p0a8a3e0a.o0aFa3d8a0a.o0aFa0a8a3b0b.q0a.a0c.z.o" },
    { 24, 31, 0, 1,
      ".s0c.u3b0a.n0a.f8a0a.n0b.f0a.n0b3a.f0a.l0c3b.f0b.j0c3c.f8a0a.j0a8a0a3c.f3a0a.j0b3d.f3a0a.k0e.a0d.a3a0a.e0hFa0c3d0c.d0aFa3h0c3fEa0a.c0a8a3i0c3eEb0a.c0a"
      "Fa3a0g.c0a3b6aEa6aEa0a.d0b.k0b6bEc0a.p0cEa6aEb0a.o0b6a0cEb0a.o0a6cEa6aEb0a.n0a6aEa6aEd0a.o0a6bEc6b0a.n0a6bEc6a0b.o0a6aEa6aEa6a0a.q0a6bEa6a0b.r0a6bEa6a"
      "Ea0a.r0a6bEa6a8a0a.r0a6a3d0a.q0a8a3c8a0a.p0a8a3d0a.p0aFa3c8a0a.q0aFa0d.s0a.h" },
    { 32, 32, -8, 0,
      ".k0h.x0a3d0b3a0a.x0a8a3d0b.y0b3a0a3c0a.r0b.e0a8a0a3b0b.e0a.k0a3aFa0a.c0a3dFa6a3a0a.c0a3a0a.j0a3b0a.b0a8a3dFa6a3b0a.b0a3a0a.j0a3aFa0a.b0a3j0c3a0a.j0a3b"
      "0a.b0a3j0a8a0b.l0a8a0b.b0a8a3b0b3e0b.m0a3a0a3a0a.a0b3b0h.o0a3c0c8b6b0cFa0a.q0a3f6cEb6a0a.s0a3fEf0a.s0b3d6aEe0a.u0d6aEe0a.w0a6cEc6a0b.w0a6dEb6a0a.w0a6c"
      "Ed0a.x0a6dEc0a.x0b6aEa6aEb0a.z0a6cEb0a.z0a6aEa6aEa0a.z0a6bEb0a.y0b6aEa6aEa0a.x0a8a3a6bEa0a.x0a3d8a0a.y0a8a3d8a0a.y0b3e0a.z0b8aFb0a.z.b0bFa0a.z.d0a.f" },
    { 32, 32, 8, 0,
      ".d0h.x0a3d0b3a0a.x0a8a3d0b.y0b3a0a3c0a.y0a8a0a3b0b.x0a3dFa6a3a0a.v0a8a3dFa6a3b0a.u0a3j0b.s0a3j0a8a.t0a8a3b0b3e0a.t0b3b0n.m0c8c3lFa0a.k0a6aEa6aEa6a3lFa"
      "0a.k0a6aEc8aEb3b0j.l0a8a6aEb6a8b0b.v0a6aEb6aEa6a0a.x0a8a6aEa0c.y0a6cEa6a0a.y0a8a6aEa6aEa0a.y0a8a6bEc0a.y0a8a6bEc0a.x0b6a0a6aEb0a.y0b6cEa0a.x0a6bEa6aEb"
      "0a.w0a8aEb6aEa6a0a.w0a3c8a6b0a.x0a8a3d0a.z0a3d8a0a.z0a8a3c0a.z.a0b8a3aFa0a.z.b0bFa0a.z.d0a.v" },
    { 24, 32, 0, 0,
      ".d0d.f0d.j0a3b8a0f3c0a.i0c3b8a3d8a0a3a0a.i0a3b0b3a0a3a0a3a0a3a0b.i0a3bFa0a.a0a3aFb3aFb0a.d0a.e0a3aFa0b.a0a3aFa6a3aFa6a0a.c0a3a0a.e0d.a0a3g0b.a0aFa0a.e"
      "0a3b0a.a0a3f0a8a0c3a0a.e0a3c0b8a3a0a3c0d.a0a.g0a3b0c3a0b3d0a.j0a3d0a8a3a0f.k0a3c6b8a0aFa0aFa0a.m0a3cEa6aEa0d.m0a3c6aEe6a0a.m0a6dEe0a.n0c6aEe0a.o0a8a6b"
      "Ec6a0b.o0a6dEc0a.p0a6bEb6aEa0a.q0a8a6bEc0a.q0a8a6bEb0a.r0a6aEa6aEb0a.r0a6aEa6aEa0a.r0a6bEb0a.q0b6aEa6aEa0a.p0a8a3a6bEa0a.p0a3d8a0a.q0a8a3d8a0a.q0b3e0a"
      ".r0b8aFb0a.t0bFa0a.v0a.e" },
    { 24, 29, 0, 3,
      ".c0d.e0e.j0a3b8a0f3c0a.b0a.h0a3b8a3d8a0a3a0a.b0a3a0a.g0b3a0a3a0a3a0a3a0b.c0aFa0a.h0b3aFb3aFb0b.c0a3a0a.i0a3aFa6a3aFa6a0b.d0a.j0a3g0b.n0a3f0a8a0b.m0a8a"
      "3a0a3c0d.m0b3a0b3d0a.o0a8a3a0f.n0a6b8a0aFa0aFa0a6a.m0a3b6aEa6a0dEa.m0a3b6bEa6aEd.m0a3c0a6aEe0b.k0a3c0b6aEc6aEb0a.j0a3c0b6fEb0a.i0a3c0a.a0a6eEb0a.j0a3b"
      "0a.b0a8b0a6bEb0a.i0a3b0a.c0b6bEc0a.i0a3c0a.c0a6aEa6aEa0a.j0a3c0a.b0a6cEa0a.l0a3c0a8a3a6bEa6a0a.l0a3bFa0a3c8a6a0a.m0a7a0b8a3d8a0a.n0a.b0b3e0a.r0b8aFb0a"
      ".t0bFa0a.v0a.f" },
    { 24, 32, 8, 0,
      ".i0b.d0c.o0a3a0b.a0a3b0b.n0a3c0a3b0b.a0c.k0b3e0a.b0aFa3a0a.i0aFa0c3c0a.b0a3c0a.g0a6aFa0a3f0a.a0a3c0a.g8a3i0a.a0a3b0a.h3j0a.a0a3b0a.d0a.c3a0b3f0a.a0a3c"
      "0a.c0aFa0b.a0a3g0c3c0a.d0a3c0a8a3c0e6b3b0a.e0a3bFa0d6bEf3a0a.f0a3b0a3eEh0a.g0a3h6aEd0b.i0b3fEd0a.m0b8c6bEb0a.o0b6a0bEb0a.o0a6aEa6aEd0a.n0a6cEc6a0a.n0a"
      "6cEd6a0a.n0a6bEa6aEa6a0b.n0a6dEa6a0a.p0a6cEa6a0a.r0a6cEa0a.r0a6bEb0a.r0a6cEa0a.r0a6c3a0a.r0a8b3c0a.p0a8a3e0a.o0aFa3d8a0a.o0aFa0a8a3b0b.q0a.a0c.q" },
    { 24, 29, 8, 3,
      ".k0b.d0c.h0a.f0a3a0b.a0a3b0a.g0aFa0a.e0a3c0a3b0b.g0a3aFa0a.d0b3e0a.h0a3b0a.c0aFa0c3c0a.h0a3b0a.a0b6aFa0a3f0a.h0a3b0b8a3i0a.h0a3b8a0a3j0a.h0b3b8a3a0b3f"
      "0a.j0a3c8a3g0a.k0a3d8a6a3a0e.l0a3d6aEb6aEa6a0a.l0a6a3b6aEg0a.l0a6bEd6aEb3a0a.l0a6aEd6a8a6a3b0a.k0c6aEb6a0a8a3c0a.j0a6dEc0b3c0a.i0a6bEa6aEd0b3c0a.h0a6b"
      "Ea6aEc6a0a.a0a3b0a.i0a6cEb6a0b.b0a3b0a.j0a6aEa6a0c.c0a3b0a.k0a6aEa6aEa0a.b0a3a0a3a0a.k0a6c8a0a.b0a3b0a.l0a8b3c0a.a0a7a3a0a.k0b8a3d0a.b0aFa0a.k0aFa3c8a"
      "0a.d0a.k0aFa0a8a3a0b.r0a.a0b.z.n" },
};

// Paso K4-67d: TEAMS: which colours of each character are its clothes (light, dark), ended by -1.
// They become light red + dark red, or light blue + dark blue
static const int gNetKeenTeamColors[NK_SKINS][5] =
{
    { -1 },               // 0 KEEN: has its own team sprites (variants 8 and 9)
    { 11, 3, -1 },        // 1 LINDSEY: dress
    { 10, 2, -1 },        // 2 ALIEN: body
    { 12, 4, -1 },        // 3 MORTIMER: shirt
    { 10, 2, -1 },        // 4 VORTICON: clothes
    { 12, 4, -1 },        // 5 COUNCIL: robe
    { 14, 6, -1 },        // 6 HELPER: suit
    { 11, 3, 14, 6, -1 }, // 7 DREAMS: clothes and helmet
    { 7, 8, -1 },         // 8 MCMIRE: trousers and the grey parts (Paso K4-75d)
    { 9, 1, -1 },         // 9 ELITE: uniform
    { 7, 8, -1 },         // 10 NINJA: suit
    { 14, 6, -1 },        // 11 MOM: dress
};

// Paso SKN1: without TEAMS, the clothes (light, dark) of players 1-8, close to the shirts of the normal Keens.
// Players 7 and 8 repeat a shirt there (only their helmet is different), so here they get their own colour
static const int gNetKeenPlayerColors[8][2] =
{
    { 13, 5 },    // player 1: purple (see below: he keeps the character's own colours)
    { 12, 4 },    // player 2: red
    { 14, 6 },    // player 3: yellow
    { 10, 2 },    // player 4: green
    {  7, 8 },    // player 5: grey
    { 11, 3 },    // player 6: light blue
    {  9, 1 },    // player 7: blue
    { 15, 7 },    // player 8: white
};

// Which clothes a character wears
const int NK_OUTFIT_OWN = 0;      // its own colours
const int NK_OUTFIT_RED = 1;      // TEAMS
const int NK_OUTFIT_BLUE = 2;     // TEAMS
const int NK_OUTFIT_PLAYER = 3;   // Paso SKN1: 3-10 = the colour of player 1-8

// Paso K4-67d: the colour to paint
inline Uint8 NetKeen_OutfitColor(const Uint8 color, const int skin, const int outfit)
{
    const int *clothes = gNetKeenTeamColors[skin];
    int at = 0;
    while (at < 4 && clothes[at] >= 0 && clothes[at] != color)
        at++;
    if (at == 4 || clothes[at] < 0)
        return color;                   // not a piece of clothing

    if (outfit == NK_OUTFIT_RED)
        return (at % 2 == 0) ? 12 : 4;
    if (outfit == NK_OUTFIT_BLUE)
        return (at % 2 == 0) ? 9 : 1;

    // Paso SKN1: player 1 keeps the character's own colours, like the normal Keen. at > 1 = the helmet of DREAMS: it stays
    const int player = outfit - NK_OUTFIT_PLAYER;
    if (player < 1 || player > 7 || at > 1)
        return color;
    // If the character already is of this player's colour he would look like player 1, so he takes the purple
    const int *wear = gNetKeenPlayerColors[player];
    if (wear[0] == clothes[0])
        wear = gNetKeenPlayerColors[0];
    return Uint8(wear[at]);
}

// Paints one picture over a sprite. The collision box stays the same, so every character plays equally.
inline void NetKeen_PaintPic(GsSprite &sprite, const NetKeenSkinPic &pic, const int skin, const int outfit)
{
    sprite.setSize(Uint8(pic.w), Uint8(pic.h));
    sprite.setOffset(Sint16(pic.offX), Sint16(pic.offY));
    sprite.createSurface(gVideoDriver.mpVideoEngine->getBlitSurface()->flags,
                         gGraphics.Palette.m_Palette);

    SDL_Surface *sfc = sprite.Surface().getSDLSurface();
    if (SDL_MUSTLOCK(sfc)) SDL_LockSurface(sfc);

    int at = 0;
    for (const char *p = pic.pix; p[0] && p[1]; p += 2)
    {
        const Uint8 color = (p[0] == '.') ? 16 : (p[0] <= '9') ? Uint8(p[0] - '0') : Uint8(p[0] - 'A' + 10);
        const Uint8 paint = NetKeen_OutfitColor(color, skin, outfit);   // Paso K4-67d
        for (int n = p[1] - 'a' + 1; n > 0 && at < pic.w*pic.h; n--, at++)
            static_cast<Uint8*>(sfc->pixels)[(at / pic.w)*sfc->pitch + at % pic.w] = paint;
    }

    if (SDL_MUSTLOCK(sfc)) SDL_UnlockSurface(sfc);
}

// Paso K56-1: Keen 5 and 6 have the same poses of Keen, but a few numbers further on.
// Takes the number of a sprite of Keen 4 and returns the one of this episode (-1 = it has no such picture)
inline int NetKeen_SpriteOfEpisode(const int sprite4, const int ep)
{
    if (ep == 4 || sprite4 <= 34)
        return sprite4;
    if (sprite4 == 35)
        return -1;                                 // looking at the wrist: only Keen 4
    if (sprite4 <= 37)
        return sprite4 - 1;                        // looking down
    if (sprite4 <= 39)
        return (ep == 5) ? sprite4 : sprite4 - 1;  // dying
    return (ep == 5) ? sprite4 + 1 : sprite4;      // shooting, poles, doors, ledges, pogo
}

// Gives the sprites of player "var" the pictures of a skin. "normal" = that player's own Keen sprites
inline void NetKeen_PaintSkin(const int var, const int skin, const std::vector<GsSprite> &normal,
                              const int outfit = NK_OUTFIT_OWN)   // Paso K4-67d
{
    auto &sprites = gGraphics.getSpriteVec(var);
    auto paint = [&](const int spriteIdx, const int pose)
    {
        if (spriteIdx < 0 || spriteIdx >= int(sprites.size()) || spriteIdx >= int(normal.size()))
            return;
        sprites[spriteIdx] = normal[spriteIdx];
        if (skin > 0 && skin < NK_SKINS)
            NetKeen_PaintPic(sprites[spriteIdx], gNetKeenSkinPics[(skin-1)*NK_SKIN_POSES + pose], skin, outfit);
        sprites[spriteIdx].optimizeSurface();   // Paso K4-67a: screen format, so the white flash keeps its shape
    };

    const int ep = gBehaviorEngine.getEpisode();   // Paso K56-1
    for (const auto &m : gNetKeenPoseMap)
        paint(NetKeen_SpriteOfEpisode(m[1], ep), m[0]);
    if (ep == 5)
    {
        paint(37, 17);   // standing on a platform
        paint(40, 21);   // stunned
    }
    else if (ep == 6)
        paint(39, 21);   // stunned
    for (int i = 0; i < 20; i++)
        paint(gNetKeenSpriteBase + NK_SPR_THROW + i, 65 + i);
}

#endif /* NETKEENSKINS_H_ */
