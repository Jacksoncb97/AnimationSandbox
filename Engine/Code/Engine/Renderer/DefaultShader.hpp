#pragma once

//--------------------------------------------------------------------------------------------
char const* g_defaultShaderSource = R"(
cbuffer CameraConstants : register(b2)
{
	float4x4 projectionMatrix;
	float4x4 viewMatrix;
}

cbuffer ModelConstants : register(b3)
{
	float4x4 modelMatrix;
	float4 modelColor;
}

Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

float GetFractionWithin(float inStart, float inEnd, float inValue)
{
	if (inStart == inEnd)
	{
		return 0.5f;
	}
	float inRange = inEnd - inStart;
	return (inValue - inStart)/inRange;
}

float Interpolate(float from, float to, float fraction)
{
	return from + fraction * (to - from);
}

float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd)
{
	float fraction = GetFractionWithin(inStart, inEnd, inValue);
	return Interpolate(outStart, outEnd, fraction);
}

struct vs_input_t
{
	float3 localPosition : POSITION;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
};

struct v2p_t
{
	float4 position : SV_Position;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
};

v2p_t VertexMain(vs_input_t input)
{
	v2p_t v2p;
	float4 localPosition = float4(input.localPosition, 1);
	float4 worldPosition = mul(modelMatrix, localPosition);
	float4 viewPosition = mul(viewMatrix, worldPosition);
	v2p.position= mul(projectionMatrix, viewPosition);
	v2p.color = input.color * modelColor;
	v2p.uv = input.uv;
	return v2p;
}

float4 PixelMain(v2p_t input) : SV_Target0
{
	float4 sampleColor = diffuseTexture.Sample(diffuseSampler, input.uv);
	float4 pixelColor = input.color * sampleColor;
	if (pixelColor.a == 0)
	{
		discard;
	}
	return pixelColor;
}
)";
