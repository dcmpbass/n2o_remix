// n2o_neon.glsl v1.02 -- final pass of n2o_neon.pfx (see there). 3D pixels (mask >= 0.5) get the
// colour split, saturation, screen-blended glow and vignette, all scaled up by u_beat; every
// other pixel (HUD, menus, sprites) is copied unchanged.
// u_strength, u_tint, u_beat, u_split, u_vig, u_sat: declared by the engine from the preset's uniform lines.
void main(){
  ivec2 p = ivec2(gl_FragCoord.xy) - u_org;
  if (texelFetch(u_mask, p, 0).r < 0.5) { o = vec4(texelFetch(u_src, p, 0).rgb, 1.0); return; }
  vec2 d = (v_uv - 0.5) * u_split * (1.0 + 3.0 * u_beat);
  vec3 c = vec3(textureLod(u_src, v_uv + d, 0.0).r, textureLod(u_src, v_uv, 0.0).g,
                textureLod(u_src, v_uv - d, 0.0).b);
  c = mix(vec3(dot(c, vec3(0.299, 0.587, 0.114))), c, u_sat);
  vec3 g = clamp(textureLod(u_glow, v_uv, 0.0).rgb * u_tint * u_strength * (1.0 + 2.5 * u_beat), 0.0, 1.0);
  c = 1.0 - (1.0 - clamp(c, 0.0, 1.0)) * (1.0 - g);
  float r = length(v_uv - 0.5) * 1.4142;
  o = vec4(c * (1.0 - u_vig * r * r), 1.0);
}
