// The colour controls: NuProcessColourFilter.

// Shader model 1 has few constants, so there they start at c0.
#ifdef SM1
#define REGISTER(r, sm1) : register(sm1)
#else
#define REGISTER(r, sm1) : register(r)
#endif

float4 bcsg REGISTER(c30, c0); // brightness, contrast, saturation, gamma
float4 cmy : register(c31);

sampler2D color_tex : register(s0);

static const float3 LUMINANCE = float3(0.3, 0.59, 0.11);

// GLOBAL: LIJ1 0x00864740 g_unk00864740 ps_2_0 processColour_px /Gpp
float4 processColour_px(float2 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(color_tex, uv);
  float luminance = dot(LUMINANCE, color.xyz);
  color.xyz = luminance - bcsg.z * (luminance - color.xyz);
  // More of one ink is more of its channel and less of the other two.
  float3 c = 0.5 - cmy.x;
  c.x = -c.x;
  float3 m = 0.5 - cmy.y;
  m.y = -m.y;
  float3 y = 0.5 - cmy.z;
  y.z = -y.z;
  float3 tint = c + m + y;
  color.xyz *= (0.5 - abs(color.xyz - 0.5)) * tint + 1;
  color.xyz = bcsg.y * (color.xyz - 0.5) + (bcsg.x + 0.5);
  return saturate(color);
}

struct FullscreenOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
};

// GLOBAL: LIJ1 0x008649c0 g_unk008649c0 vs_1_1 processColourSM1_vx /Gpp
FullscreenOut processColourSM1_vx(float4 position : POSITION) {
  FullscreenOut OUT;
  OUT.position = position;
  OUT.uv = position.xy * 0.5 + 0.5;
  OUT.uv.y = 1 - OUT.uv.y;
  return OUT;
}

// GLOBAL: LIJ1 0x00864a68 g_unk00864a68 ps_1_1 processColourSM1_px /Gpp /LD /DSM1=1
float4 processColourSM1_px(float2 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(color_tex, uv);
  float luminance = dot(LUMINANCE, color.xyz);
  color.xyz = luminance - bcsg.z * (luminance - color.xyz);
  return color;
}
