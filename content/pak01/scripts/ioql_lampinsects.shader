// The moths and flies at the lamps (cg_lampInsects).  The offset marks it as no
// soft sprite (r_softSprites): a speck has no edge to soften, and must not be
// what asks for the copy of the scene depth.
ioqlLampInsect
{
	nopicmip
	cull none
	polygonOffset
	sort additive
	{
		map gfx/misc/ioql_fly.png
		blendFunc GL_ONE GL_ONE_MINUS_SRC_ALPHA
		rgbGen exactVertex
		alphaGen vertex
	}
}
