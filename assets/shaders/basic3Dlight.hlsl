Texture2D shaderTexture : register(t0);
SamplerState SampleType : register(s0);

cbuffer MatrixBuffer
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer LightBuffer
{
    float3 lightDirection;
    float padding;
    float4 lightColor;
};

struct VertexInputType
{
    float4 position : POSITION;
    float4 diffuse : DIFFUSE;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

struct PixelInputType
{
    float4 position : SV_POSITION;
    float4 diffuse : DIFFUSE;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

PixelInputType VertexShaderEntry(VertexInputType input)
{
    PixelInputType output;
    
    input.position.w = 1.0f;
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    output.normal = mul(input.normal, (float3x3)worldMatrix);
    output.normal = normalize(output.normal);
    
    output.tex = input.tex;
    output.diffuse = input.diffuse;
    
    return output;
}

float4 PixelShaderEntry(PixelInputType input) : SV_TARGET
{
    float4 textureColor = shaderTexture.Sample(SampleType, input.tex);
    
    float lightIntensity = saturate(dot(input.normal, normalize(-lightDirection)));

    float4 ambient = float4(0.15f, 0.15f, 0.15f, 1.0f);
    float4 diffuseLight = (lightColor * lightIntensity);
    
    return (textureColor * input.diffuse * saturate(ambient + diffuseLight));
}
