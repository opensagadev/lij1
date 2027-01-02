// Shadows and lights drawn over the finished picture, from its depth, normals
// and materials.
//
// The game's copies of the pixel programs hold their debug data: the file they
// came from, the line of each instruction and the names of the variables. The
// #lines give those lines back, and some lines look odd because the compiled
// code asks for them, such as two ways to write the same comparison.
//
// READ_DEPTH and READ_SHADOW say how the depth and the shadow map are stored
// (the readDepth functions).
// Without SPOT or POINT the shadow is the sun's, in two maps: A for what is near,
// B for what is far. Without SPOT the light is a point.
// ACCUMULATE keeps the darkest shadow so far.

#ifndef READ_DEPTH
#define READ_DEPTH readDepthFloat
#endif
#ifndef READ_SHADOW
#define READ_SHADOW READ_DEPTH
#endif

float4x4 viewProj : register(c0);
float4x4 world : register(c16);
float4 screen_size : register(c45);
float4 projection_params : register(c49);
float4 frustum_params : register(c50);

float3 g_ShadowLightDirPos : register(c133);
float4 g_ShadowParams1 : register(c134); // x: how dark; y: scale of the distance for the blur; z: the blur factor
float4 g_ShadowParams2 : register(c136); // x: where map B starts; yz: distance where it fades, how fast; w: where it ends
float4x4 g_ShadowTransformA : register(c137);
float4 g_ShadowProjectionParamsA1 : register(c141);
float4 g_ShadowProjectionParamsA2 : register(c142);
float4 g_ShadowBiasA : register(c143); // x: along the normal; y: for the depth; zw: distance where it fades, how fast
float4x4 g_ShadowTransformB : register(c144);
float4 g_ShadowProjectionParamsB1 : register(c148);
float4 g_ShadowProjectionParamsB2 : register(c149);
float4 g_ShadowBiasB : register(c150);
float4 shadowScreenParams : register(c160); // levels: lowest, highest; scales of the distances
float4 lightPosRadius : register(c170);
float4 lightColor : register(c171);
float4 lightParams1 : register(c172); // specular, ambient, diffuse
float4x4 spotViewProj : register(c173);

sampler2D depth_tex : register(s0);
sampler2D stencilValues_tex : register(s1);
sampler2D normal_tex : register(s2);
sampler2D previousLuminance_tex : register(s3);
sampler2D shadows_tex0 : register(s4);
sampler2D shadows_tex1 : register(s5);
sampler2D luminance_tex : register(s5);
sampler2D albedo_tex : register(s6);

struct Interpolants {
  float4 coords : TEXCOORD0; // zw: position at distance 1; both by w for a light's volume
  float4 projection_params : TEXCOORD1; // y: w
};

struct Vertex {
  float4 position : POSITION;
  Interpolants interpolants;
};

// GLOBAL: LIJ1 0x00842fa8 g_unk00842fa8 vs_3_0 deferredScene_vx
Vertex deferredScene_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  Vertex OUT;
  OUT.position = position;
  OUT.interpolants.coords.xy = uv;
  OUT.interpolants.coords.zw = (uv - 0.5) * frustum_params.yw * float2(1, -1);
  OUT.interpolants.projection_params = projection_params;
  return OUT;
}

// GLOBAL: LIJ1 0x00843378 g_unk00843378 vs_3_0 deferredVolume_vx
Vertex deferredVolume_vx(float4 position : POSITION) {
  Vertex OUT;
  float4 projected = mul(mul(position, world), viewProj);
  OUT.interpolants.coords.xy = projected.xy * float2(0.5, -0.5) + projected.w * 0.5;
  OUT.interpolants.coords.zw = projected.xy * frustum_params.yw * 0.5;
  OUT.position = projected;
  OUT.position.x -= 1 / screen_size.x;
  OUT.position.y += 1 / screen_size.y;
  OUT.interpolants.projection_params = projection_params;
  OUT.interpolants.projection_params.y = projected.w;
  return OUT;
}

// The shadows over the scene, from the deferredshadowscene_px picture: the
// further away what throws them is, the smaller the level they are read from.
// The highest level holds the averages of the whole picture.
// GLOBAL: LIJ1 0x00843110 g_unk00843110 ps_3_0 shadowScreen_px
half4 shadowScreen_px(half2 uv : TEXCOORD0) : COLOR {
  half lowest = shadowScreenParams.x;
  half highest = shadowScreenParams.y;
  half distanceScale = shadowScreenParams.z;
  half cameraScale = shadowScreenParams.w;
  half levels = highest - lowest;
  half4 average = tex2Dlod(luminance_tex, half4(uv, 0, shadowScreenParams.y));
  half shadowDistance = average.y / average.z;
  half cameraDistance = (1 - average.w) / average.z;
  half level = lowest + levels * shadowDistance * distanceScale;
  level += cameraDistance * (highest - level) * cameraScale;
  level = clamp(level, 0, highest);
  half4 shadow = tex2Dlod(luminance_tex, half4(uv, 0, level));
  half4 albedo = tex2D(albedo_tex, uv);
  return half4(0, 0, 0, shadow.x * (1 - albedo.x));
}

#line 157 "c:\Projects\INDY_BRANCH\nu2api\nu3d\Shaders\deferredFilter.hlsl"
float readDepthFloat(sampler2D tex, float2 coords) { return tex2D(tex, coords).x; }

#line 161
float readDepthARG(sampler2D tex, float2 coords) {

  float4 depthColor = tex2D(tex, coords);

  return dot(floor(depthColor.wxy * 255 + 0.5), float3(65536, 256, 1) / 16777215);
}

#line 169
float readDepthRGB(sampler2D tex, float2 coords) {

  float3 depthColor = tex2D(tex, coords).xyz;

  return dot(floor(depthColor * 255 + 0.5), float3(65536, 256, 1) / 16777215);
}

// Where a point of the picture is from the camera, from its depth.
#line 287
float4 computeFragmentEye(float zProj, float4 coords, float4 params) {

  float zFragEye = params.x / (1 - zProj * params.w);


  return float4(coords.zw * zFragEye / params.x, zFragEye, 1);
}

// How dark a point is. Also tells the shadow's blur: how far from the point what
// throws it is, whether there is any, and how far the point is from the camera.
#line 312
half computeShadow(sampler2D shadows_tex, float4 fragPosLightProj, float zFragEye, float4 bias, float4 projection1,
                   float4 projection2, float zProj, half NL, out half out_shadowDistance, out half out_shadowBlurFactor,
                   out half out_cameraDistance) {
  half lightIntensity = 1;
  float4 occluderPosLight;
  out_shadowDistance = 0;
  out_shadowBlurFactor = 1;
  out_cameraDistance = 1;
#line 322
  occluderPosLight.z = READ_SHADOW(shadows_tex, fragPosLightProj.xy);
#line 322
  if (occluderPosLight.z >= 1) occluderPosLight.z = 1000;
#line 327
  if (fragPosLightProj.z * bias.y > occluderPosLight.z) {

#line 330
    lightIntensity = saturate((zFragEye - bias.z) * bias.w);

    float4 occluder = occluderPosLight;
#line 333
    occluder.xy = fragPosLightProj.xy;
#line 333
    occluder.w = 1;
#line 333
    float zOccluder = dot(occluder, projection1) / dot(occluder, projection2);
    float zFragment = dot(float4(fragPosLightProj.xyz, 1), projection1) / dot(float4(fragPosLightProj.xyz, 1), projection2);


    out_shadowDistance = zFragment - zOccluder;


    out_shadowDistance = min(out_shadowDistance * g_ShadowParams1.y, 1);


#line 343
    out_shadowBlurFactor = g_ShadowParams1.z;
#line 348
    out_cameraDistance = (zProj - 0.6) / 0.4;
  }
#if defined(SPOT) || defined(POINT)
#line 354
  return 1 - lightIntensity;
#else
#line 358
  half shadowIntensity = 1 - min(NL * 2, lightIntensity);
  return shadowIntensity;
#endif
}

// The same for a point that is moved off its surface first, against shadows on itself.
#line 375
half computeShadow(sampler2D shadows_tex, float4 fragPosEye, half3 fragNormal, float4x4 transform, float4 bias, float4 projection1,
                   float4 projection2, float zProj, half NL, out half out_shadowDistance, out half out_shadowBlurFactor,
                   out half out_cameraDistance) {
#line 381
  fragPosEye.xyz += fragNormal * bias.x;
#line 385
  float4 fragPosLightProj = mul(fragPosEye, transform);
  fragPosLightProj.xyz /= fragPosLightProj.w;
  return computeShadow(shadows_tex, fragPosLightProj, fragPosEye.z, bias, projection1, projection2, zProj, NL, out_shadowDistance,
                       out_shadowBlurFactor, out_cameraDistance);
}

// GLOBAL: LIJ1 0x0084b5e8 g_unk0084b5e8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG
// GLOBAL: LIJ1 0x00855728 g_unk00855728 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DSPOT=1
// GLOBAL: LIJ1 0x0085d6f8 g_unk0085d6f8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DPOINT=1
// GLOBAL: LIJ1 0x0084ca88 g_unk0084ca88 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1
// GLOBAL: LIJ1 0x00859618 g_unk00859618 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LIJ1 0x008619c8 g_unk008619c8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LIJ1 0x00847828 g_unk00847828 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat
// GLOBAL: LIJ1 0x0084f808 g_unk0084f808 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat
// GLOBAL: LIJ1 0x00854880 g_unk00854880 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DSPOT=1
// GLOBAL: LIJ1 0x008566e8 g_unk008566e8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DSPOT=1
// GLOBAL: LIJ1 0x0085c758 g_unk0085c758 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DPOINT=1
// GLOBAL: LIJ1 0x0085e7b0 g_unk0085e7b0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DPOINT=1
// GLOBAL: LIJ1 0x00848b40 g_unk00848b40 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1
// GLOBAL: LIJ1 0x00850bf0 g_unk00850bf0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1
// GLOBAL: LIJ1 0x008586c8 g_unk008586c8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LIJ1 0x0085a680 g_unk0085a680 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LIJ1 0x00860980 g_unk00860980 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LIJ1 0x00862b28 g_unk00862b28 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LIJ1 0x00843608 g_unk00843608 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LIJ1 0x008538c0 g_unk008538c0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
// GLOBAL: LIJ1 0x0085b6a0 g_unk0085b6a0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DPOINT=1
// GLOBAL: LIJ1 0x00844aa8 g_unk00844aa8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1
// GLOBAL: LIJ1 0x00857660 g_unk00857660 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LIJ1 0x0085f820 g_unk0085f820 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1 /DPOINT=1
#line 405
half4 deferredshadowscene_px(Interpolants interpolants) : COLOR {
#if defined(SPOT) || defined(POINT)
#line 414
  float4 coords = interpolants.coords / interpolants.projection_params.y;
#else
  float4 coords = interpolants.coords;
#endif
  float zProj = READ_DEPTH(depth_tex, coords.xy);
  half4 fragPosEye = computeFragmentEye(zProj, coords, interpolants.projection_params);
#if defined(SPOT) || defined(POINT)
#line 427
  half3 lightDir = g_ShadowLightDirPos - fragPosEye.xyz;
  half attenuationDistance = length(lightDir);
  lightDir /= attenuationDistance;
#else
  half3 lightDir = g_ShadowLightDirPos;
#endif
#line 435
  half3 GBufferNormal = tex2D(normal_tex, coords.xy).xyz * 2 - 1;
#if !defined(SPOT) && !defined(POINT)
#line 440
  bool allowSelfShadow = 1 != tex2D(stencilValues_tex, coords.xy).y;
#endif
#line 444
  half3 fragNormal = half3(GBufferNormal.xy, -sqrt(1 - GBufferNormal.x * GBufferNormal.x - GBufferNormal.y * GBufferNormal.y));
#line 447
  half NL = dot(fragNormal, lightDir);
#if defined(SPOT) || defined(POINT)
#line 462
  fragPosEye.xyz += fragNormal * g_ShadowBiasA.x;
#line 466
  float4 fragPosLightProj = mul(fragPosEye, g_ShadowTransformA);
  fragPosLightProj.xyz /= fragPosLightProj.w;
#endif
#line 470
  half out_shadowIntensity = 0;
  float out_shadowDistance = 0;
  float out_shadowBlurFactor = 1;
  float out_cameraDistance = 1;
#line 474
  if (NL > 0) {
#if defined(SPOT) || defined(POINT)
#line 480
    out_shadowIntensity = computeShadow(shadows_tex0, fragPosLightProj, fragPosEye.z, g_ShadowBiasA, g_ShadowProjectionParamsA1,
                                        g_ShadowProjectionParamsA2, zProj, NL, out_shadowDistance, out_shadowBlurFactor,
                                        out_cameraDistance);
#else
#line 489
    if (!allowSelfShadow) {
      fragNormal = lightDir;
      NL = 1;
    }
#line 513
    if (fragPosEye.z < g_ShadowParams2.x)
      out_shadowIntensity = computeShadow(shadows_tex0, fragPosEye, fragNormal, g_ShadowTransformA, g_ShadowBiasA,
                                          g_ShadowProjectionParamsA1, g_ShadowProjectionParamsA2, zProj, NL,
                                          out_shadowDistance, out_shadowBlurFactor, out_cameraDistance);
    else
      out_shadowIntensity = computeShadow(shadows_tex1, fragPosEye, fragNormal, g_ShadowTransformB, g_ShadowBiasB,
                                          g_ShadowProjectionParamsB1, g_ShadowProjectionParamsB2, zProj, NL,
                                          out_shadowDistance, out_shadowBlurFactor, out_cameraDistance);
  } else {
#line 474
    out_shadowIntensity = allowSelfShadow;
#endif
  }
#line 530
  out_shadowIntensity *= g_ShadowParams1.x;
#if defined(SPOT) || defined(POINT)
#line 534
  half2 temp = half2(-1, 1) + half2(2, -2) * fragPosLightProj.xy;
#endif
#ifdef SPOT
#line 553
  out_shadowIntensity *= 1 - saturate((fragPosLightProj.w - g_ShadowParams2.y) * g_ShadowParams2.z);
#line 556
  out_shadowIntensity *= 1 - saturate(dot(temp, temp));
#endif
#ifdef POINT
#line 541
  out_shadowIntensity *= (fragPosLightProj.w > g_ShadowParams2.w);
#line 544
  out_shadowIntensity *= temp.x * temp.x >= 1 ? 0 : 1;
  out_shadowIntensity *= temp.y * temp.y >= 1 ? 0 : 1;
#line 548
  out_shadowIntensity *= 1 - saturate(g_ShadowParams2.z * (attenuationDistance - g_ShadowParams2.y));
#endif
#ifdef ACCUMULATE
#line 566
  half4 previousSample = tex2D(previousLuminance_tex, coords.xy);
#line 573
  half4 result = half4(out_shadowIntensity, out_shadowDistance, out_shadowBlurFactor, out_cameraDistance);
#line 573
  return out_shadowIntensity >= previousSample.x ? result : previousSample;
#else
  return half4(out_shadowIntensity, out_shadowDistance, out_shadowBlurFactor, out_cameraDistance);
#endif
}

#line 667
float3 light_computeLambertAndPhong(float3 fragPosEye, float2 coords, float3 L) {
#line 679
  float4 albedo = tex2D(albedo_tex, coords);

  float4 normalSpecular = tex2D(normal_tex, coords);
  normalSpecular.xy = normalSpecular.xy * 2 - 1;

  float4 stencilValues = tex2D(stencilValues_tex, coords);
#line 688
  float3 N = float3(normalSpecular.xy, -sqrt(1 - normalSpecular.x * normalSpecular.x - normalSpecular.y * normalSpecular.y));
  float3 R = -reflect(L, N);
  float3 I = normalize(-fragPosEye);
#line 696
  float diffuseDot = max(dot(L, N), 0);
  float specularDot = max(dot(I, R), 0);

  float specPower = stencilValues.w * 100;

  float gloss = abs(normalSpecular.z * 40 - 20);

  float3 iDiffuse = albedo.xyz * lightParams1.z * (diffuseDot + lightParams1.y);
  float3 iSpecular = pow(specularDot, specPower) * (gloss * lightParams1.x);

  return (iDiffuse + iSpecular) * lightColor.xyz;
}

// GLOBAL: LIJ1 0x0084dfe0 g_unk0084dfe0 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthARG
// GLOBAL: LIJ1 0x0084eb50 g_unk0084eb50 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthARG /DSPOT=1
// GLOBAL: LIJ1 0x00849f18 g_unk00849f18 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthFloat
// GLOBAL: LIJ1 0x0084a9d8 g_unk0084a9d8 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthFloat /DSPOT=1
// GLOBAL: LIJ1 0x00846000 g_unk00846000 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LIJ1 0x00852098 g_unk00852098 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LIJ1 0x00846b70 g_unk00846b70 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
// GLOBAL: LIJ1 0x00852c08 g_unk00852c08 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
#line 713
float4 deferredlight3d_px(Interpolants In) : COLOR {
#line 717
  float4 coords = In.coords / In.projection_params.y;

  float zProj = READ_DEPTH(depth_tex, coords.xy);
  float4 fragPosEye = computeFragmentEye(zProj, coords, In.projection_params);


  float3 L = lightPosRadius.xyz - fragPosEye.xyz;



  half distance = length(L);
  L /= distance;

  float3 light = light_computeLambertAndPhong(fragPosEye.xyz, coords.xy, L);

#line 733
  float inside = -(distance - lightColor.w);
  half attenuation = saturate(1 - inside * -lightPosRadius.w);
#ifdef SPOT
#line 738
  float4 fragPosLight = mul(fragPosEye, spotViewProj);
  fragPosLight.xy /= fragPosLight.w;
#line 743
  attenuation *= saturate((half)(1 - dot(fragPosLight.xy, fragPosLight.xy)));
#endif
#line 747
  return float4(light * attenuation, 1);
}
