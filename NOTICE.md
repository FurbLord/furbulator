# Notices and disclaimers

## Disclaimer

furbulator is an independent, unofficial project. It is not affiliated with, endorsed by, sponsored
by or approved by Hasbro, Inc., GeneralPlus Technology Inc., Nordic Semiconductor ASA, Bosch Sensortec
GmbH or any other company whose products are mentioned.

**Furby** and **Furby Connect** are trademarks of Hasbro, Inc. Other product and company names are
trademarks of their respective owners. They are used here only to identify the hardware being emulated.

The emulator's own code was written from public chip documentation and from studying how the device
behaves. It contains no code from Hasbro or the toy's manufacturers. A few graphics-engine parts are
derived from MAME (see below).

**ROM pack.** `furby-connect.fcrom` (published as a release download, used from `roms/`) contains data
read from a Furby Connect: the
contents of its NAND flash (firmware, sounds, graphics, animations) and of its main chip's internal
ROM. That data is the property of its respective copyright holders. It is **not** covered by
furbulator's MIT license, and no rights to it are granted by this project. It is included so the
emulator can be studied and run for preservation, research and interoperability. If you are a rights
holder and object to its inclusion, please open an issue.

The software is provided "as is", without warranty of any kind (see LICENSE). Nothing in this project
is intended for use on, or makes changes to, a real toy. Commands and behaviours documented here
(for example DLC uploads or the "static glitch") have been reported by the community to misbehave or
damage real devices; try them on real hardware at your own risk.

## Third-party components

### Dear ImGui (`third_party/imgui/`)
v1.91.5, unmodified, by Omar Cornut. MIT License; full text in `third_party/imgui/LICENSE.txt`.

> Copyright (c) 2014-2024 Omar Cornut

### miniz (`third_party/miniz/`)
3.0.2, unmodified. MIT License; full text in `third_party/miniz/LICENSE`. Used for ROM pack
compression.

> Copyright 2013-2014 RAD Game Tools and Valve Software
> Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC

### SDL2
When SDL2 is not installed, the build downloads SDL2 2.30.9 and links it into the program. SDL2 is
distributed under the zlib License:

> Copyright (C) 1997-2024 Sam Lantinga <slouken@libsdl.org>
>
> This software is provided 'as-is', without any express or implied warranty. In no event will the
> authors be held liable for any damages arising from the use of this software.
>
> Permission is granted to anyone to use this software for any purpose, including commercial
> applications, and to alter it and redistribute it freely, subject to the following restrictions:
>
> 1. The origin of this software must not be misrepresented; you must not claim that you wrote the
>    original software. If you use this software in a product, an acknowledgment in the product
>    documentation would be appreciated but is not required.
> 2. Altered source versions must be plainly marked as such, and must not be misrepresented as being
>    the original software.
> 3. This notice may not be removed or altered from any source distribution.

### MAME-derived code
`src/gpl_video_render.cpp`, `include/furby/gpl_video_render.h`, `src/gpl_mame_derived.cpp` and
`include/furby/gpl_mame_derived.h` port behaviour (sprite/tilemap renderer, palette and sprite RAM,
video DMA and interrupt, cache control) from MAME's `src/devices/machine/gpl_renderer.cpp`,
`generalplus_gpl162xx_soc_video.cpp` and `generalplus_gpl162xx_soc.cpp`, which carry this license:

> license: BSD-3-Clause
> copyright-holders: David Haywood, Ryan Holtz
>
> Redistribution and use in source and binary forms, with or without modification, are permitted
> provided that the following conditions are met:
>
> 1. Redistributions of source code must retain the above copyright notice, this list of conditions
>    and the following disclaimer.
> 2. Redistributions in binary form must reproduce the above copyright notice, this list of
>    conditions and the following disclaimer in the documentation and/or other materials provided
>    with the distribution.
> 3. Neither the name of the copyright holder nor the names of its contributors may be used to
>    endorse or promote products derived from this software without specific prior written
>    permission.
>
> THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR
> IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
> FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
> CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
> DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
> DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER
> IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
> OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

## Credits

Research the emulator builds on (used as references, no code copied): Jeija's **bluefluff**
(Bluetooth protocol and action list), the **furbhax** team (NAND and SPI dumps, hardware notes),
Context Information Security's **Furby** tools (DLC format), **furby-web-bluetooth**, the
**unSP** CPU documentation, GeneralPlus chip documentation, and the Official Furby Wiki and New Furby
Wiki communities.
