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
 * Assign units per pass. Samplers in one program need distinct units, and
 * each pass binds its own textures before drawing. GL_BindMultiTexture
 * caches only the first NUM_TEXTURE_BUNDLES units.
 */
#define TEXUNITS_MAIN(X) \
    X(TB_DIFFUSEMAP, 0) \
    X(TB_LIGHTMAP, 1) \
    X(TB_NORMALMAP, 2) \
    X(TB_DELUXEMAP, 3) \
    X(TB_SPECULARMAP, 4) \
    X(TB_SHADOWMAP, 5) \
    X(TB_CUBEMAP, 6)

/* Shared unit numbers for programs with different inputs. */
#define TEXUNITS_MAIN_ALIASES(X) \
    X(TB_COLORMAP, 0) \
    X(TB_LEVELSMAP, 1) \
    X(TB_SHADOWMAP3, 1) \
    X(TB_SHADOWMAP2, 3) \
    X(TB_SHADOWMAP4, 6) \
    X(NUM_TEXTURE_BUNDLES, 7)

#define TEXUNITS_SHADOWMASK(X) \
    X(TB_COLORMAP, _) \
    X(TB_SHADOWMAP, _) \
    X(TB_SHADOWMAP2, _) \
    X(TB_SHADOWMAP3, _) \
    X(TB_SHADOWMAP4, _)
#define TEXUNITS_TONEMAP(X) \
    X(TB_COLORMAP, _) \
    X(TB_LEVELSMAP, _)
#define TEXUNITS_DEPTHPOST(X) \
    X(TB_COLORMAP, _) \
    X(TB_LIGHTMAP, _) \
    X(TB_NORMALMAP, _)

/* smoke over lava (tr_heathaze.c): the depth, and a 3D noise that is unbound again after the draw */
#define TEXUNITS_LAVASMOKE(X) \
    X(LAVA_NOISE_TMU, 1)
#define TEXUNITS_LAVASMOKE_READS(X) \
    X(TB_COLORMAP, _) \
    TEXUNITS_LAVASMOKE(X)

#define TEXUNIT_ENUM(name, unit) name = unit,
enum { TEXUNITS_MAIN(TEXUNIT_ENUM) TEXUNITS_MAIN_ALIASES(TEXUNIT_ENUM) };
enum { TEXUNITS_LAVASMOKE(TEXUNIT_ENUM) };

/* Summing the unit bits equals ORing them only when each unit is distinct. */
#define TEXUNIT_SUM(name, unit) +(1ull << (name))
#define TEXUNIT_OR(name, unit) | (1ull << (name))
#define TEXUNITS_DISTINCT(LIST) typedef char LIST##_share_a_unit[(0 LIST(TEXUNIT_SUM)) == (0 LIST(TEXUNIT_OR)) ? 1 : -1]
TEXUNITS_DISTINCT(TEXUNITS_MAIN);
TEXUNITS_DISTINCT(TEXUNITS_SHADOWMASK);
TEXUNITS_DISTINCT(TEXUNITS_TONEMAP);
TEXUNITS_DISTINCT(TEXUNITS_DEPTHPOST);
TEXUNITS_DISTINCT(TEXUNITS_LAVASMOKE_READS);

#endif
