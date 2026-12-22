uniform sampler2D u_DiffuseMap;

uniform int       u_AlphaTest;

// soft sprites (tr_softsprites.c): a blended sprite fades where it meets the
// scene behind it instead of being cut along a line
uniform sampler2D u_SoftDepthMap;
uniform vec4      u_SoftParams;  // x 1 / fade distance (0 off), y 0 fade alpha, 1 colour and alpha, 2 colour to white, 3 debug
uniform vec4      u_ViewInfo;    // x zFar / zNear, y zFar, zw 1 / depth texture size

varying vec2      var_DiffuseTex;

varying vec4      var_Color;

void main()
{
	vec4 color  = texture2D(u_DiffuseMap, var_DiffuseTex);

	float alpha = color.a * var_Color.a;
	if (u_AlphaTest == 1)
	{
		if (alpha == 0.0)
			discard;
	}
	else if (u_AlphaTest == 2)
	{
		if (alpha >= 0.5)
			discard;
	}
	else if (u_AlphaTest == 3)
	{
		if (alpha < 0.5)
			discard;
	}

	gl_FragColor.rgb = color.rgb * var_Color.rgb;
	if (u_SoftParams.x > 0.0)
	{
		float fragZ  = u_ViewInfo.y / mix(u_ViewInfo.x, 1.0, gl_FragCoord.z);
		float sceneZ = u_ViewInfo.y / mix(u_ViewInfo.x, 1.0, texture2D(u_SoftDepthMap, gl_FragCoord.xy * u_ViewInfo.zw).r);
		// also off the near plane, which cuts a sprite the camera is in
		float soft = clamp((sceneZ - fragZ) * u_SoftParams.x, 0.0, 1.0)
		           * clamp((fragZ - u_ViewInfo.y / u_ViewInfo.x) * u_SoftParams.x, 0.0, 1.0);
		soft = soft * soft * (3.0 - 2.0 * soft);
		if (u_SoftParams.y < 0.5)
			alpha *= soft;
		else if (u_SoftParams.y < 1.5)
		{
			gl_FragColor.rgb *= soft;
			alpha *= soft;
		}
		else if (u_SoftParams.y < 2.5)
			gl_FragColor.rgb = mix(vec3(1.0), gl_FragColor.rgb, soft);
		else
		{
			// r_softSprites 2: what fades and what does not
			gl_FragColor.rgb = vec3(1.0 - soft, soft, 0.0);
			alpha = 1.0;
		}
	}
	gl_FragColor.a = alpha;
}
