/*
===========================================================================
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
===========================================================================
*/
#ifndef TR_TEXUNITS_H
#define TR_TEXUNITS_H

/*
Every texture unit of the renderer, one list a pass.  Units are chosen here
and nowhere else.

Two samplers of one program must not share a unit: a 2D and a shadow sampler
on the same one make every draw of the program fail on NVIDIA, and two of the
same type read the same texture.  The compiler checks each list, and
GLSL_CheckTextureUnits checks what every linked program really got.

Units 0 to 6 (NUM_TEXTURE_BUNDLES) are tracked by GL_BindMultiTexture.  The
units of an effect's own pass start at 7, and passes reuse each other's: each
binds what it reads before it draws.  That includes the main pass, so a texture
that it reads from unit 7 up is bound again before the draws that read it.

To add a sampler: take a unit that is free in its pass's list (the main pass
has 8, 9 and 14 left) and stay under 16 samplers a program, all GL 4.1 gives
to a stage.
*/

/* the lighting pass: lightall, generic, dlight, pshadow */
#define TEXUNITS_MAIN(X) \
    X(TB_DIFFUSEMAP, 0) \
    X(TB_LIGHTMAP, 1) \
    X(TB_NORMALMAP, 2) \
    X(TB_DELUXEMAP, 3) \
    X(TB_SPECULARMAP, 4) \
    X(TB_SHADOWMAP, 5) \
    X(TB_CUBEMAP, 6)

/* second names of the main pass's units, for the programs below that read other things there */
#define TEXUNITS_MAIN_ALIASES(X) \
    X(TB_COLORMAP, 0) \
    X(TB_LEVELSMAP, 1) \
    X(TB_SHADOWMAP3, 1) \
    X(TB_SHADOWMAP2, 3) \
    X(TB_SHADOWMAP4, 6) \
    X(NUM_TEXTURE_BUNDLES, 7)

/* full screen programs of tr_glsl.c, on the tracked units */
#define TEXUNITS_SHADOWMASK(X) /* the sun shadow mask */ \
    X(TB_COLORMAP, _) \
    X(TB_SHADOWMAP, _) \
    X(TB_SHADOWMAP2, _) \
    X(TB_SHADOWMAP3, _) \
    X(TB_SHADOWMAP4, _)
#define TEXUNITS_TONEMAP(X) /* tone mapping, film (its LUT) and the QL bloom */ \
    X(TB_COLORMAP, _) \
    X(TB_LEVELSMAP, _)
#define TEXUNITS_DEPTHPOST(X) /* dof, refraction, shock waves, plasma, heat haze, depth blur: colour, depth, water depth */ \
    X(TB_COLORMAP, _) \
    X(TB_LIGHTMAP, _) \
    X(TB_NORMALMAP, _)

#define TEXUNIT_ENUM(name, unit) name = unit,
enum { TEXUNITS_MAIN(TEXUNIT_ENUM) TEXUNITS_MAIN_ALIASES(TEXUNIT_ENUM) };

/*
Compile time checks: the sum of one bit a unit equals their union only when no
unit comes twice.  A clash makes the array size negative, and the name of the
array says which list it is in.
*/
#define TEXUNIT_SUM(name, unit) +(1ull << (name))
#define TEXUNIT_OR(name, unit) | (1ull << (name))
#define TEXUNITS_DISTINCT(LIST) typedef char LIST##_share_a_unit[(0 LIST(TEXUNIT_SUM)) == (0 LIST(TEXUNIT_OR)) ? 1 : -1]
TEXUNITS_DISTINCT(TEXUNITS_MAIN);
TEXUNITS_DISTINCT(TEXUNITS_SHADOWMASK);
TEXUNITS_DISTINCT(TEXUNITS_TONEMAP);
TEXUNITS_DISTINCT(TEXUNITS_DEPTHPOST);

#endif
