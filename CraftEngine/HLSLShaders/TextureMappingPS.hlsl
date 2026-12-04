struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPosition : TEXCOORD1;
    float3 tangent : TANGENT;
    float3 bitangent : BITANGENT;
};

// camera constant buffer
cbuffer CameraBuffer : register(b1)
{
    row_major matrix view;
    row_major matrix projection;
    
    float3 cameraPosition;
    float cameraPadding;
};

// light constant buffer
cbuffer LightBuffer : register(b2)
{
    float3 lightDirection;
    float lightIntensity;
    float3 lightColor;
    float ambientIntensity;
};

// material buffer
cbuffer TextureMappingMaterialBufferData : register(b3)
{
    uint useNormalMap;
    uint useSpecularMap;
    float specularStrength;
    float specularPower;
};

// texture
Texture2D diffuseTexture : register(t0);
Texture2D normalTexture : register(t1);
Texture2D specularTexture : register(t2);

// sampler
SamplerState diffuseSampler : register(s0);
SamplerState normalSampler : register(s1);
SamplerState specularSampler : register(s2);


float3 ResolveWorldNormal(VSOutput input)
{
    // get vertex normal
    float3 vertexNormal = normalize(input.normal);
    
    // if not using normal map
    if (useNormalMap == 0)
    {
        return vertexNormal;
    }

    // get tangetn and bitangent
    float3 tangent = normalize(input.tangent);
    float3 bitangent = normalize(input.bitangent);
    
    // make tangent to world transformation matrix
    float3x3 tangentToWorld = float3x3(tangent, bitangent, vertexNormal);

    // get tangent normal from normalMap texture
    float3 tangentNormal = normalTexture.Sample(normalSampler, input.uv).xyz;
    // make range 0 ~ 1 to -1 ~ 1
    tangentNormal = normalize(tangentNormal * 2.0f - 1.0f);
    
    // transform tangent normal to world normal and return
    return normalize(mul(tangentNormal, tangentToWorld));
}

// vertex shader output = pixel shader input
float4 main(VSOutput input) : SV_TARGET
{
    float4 baseColor = diffuseTexture.Sample(diffuseSampler, input.uv);
	
    // get world normal
    //float3 worldNormal = normalize(input.normal);
    float3 worldNormal = ResolveWorldNormal(input);
    
    // surface to light vector
    float3 surfaceToLight = normalize(-lightDirection);
    
    // view direction - reverse for Dot
    float3 viewDirection = normalize(cameraPosition - input.worldPosition);
    
    // N dot L - saturate for remove negative
    float nDotL = saturate(dot(worldNormal, surfaceToLight));
    
    // specular
    float specularFactor = 0.0f;
    
    // use if the light got meaning
    if (nDotL > 0.0f)
    {
        // phong shader - get reflection vector
        //float3 reflectionDirection = reflect(-surfaceToLight, worldNormal);
        //specularFactor = pow(saturate(dot(reflectionDirection, viewDirection)), 32.0f);
        
        // blinn-phong shader
        float3 halfVector = normalize(surfaceToLight + viewDirection);
        specularFactor = pow(saturate(dot(halfVector, worldNormal)), specularPower);
    }
    
    float halfLambert = pow(nDotL * 0.5f + 0.5f, 2);
    
    // ambient light
    float3 ambient = baseColor.rgb * ambientIntensity;
    
    // diffuse light
    float3 diffuse = baseColor.rgb * lightColor * lightIntensity * halfLambert;
    
    // specular light
    float specularMask = 1;
    if (useSpecularMap != 0)
    {
        specularMask = specularTexture.Sample(specularSampler, input.uv).r;
    }
    
    float3 specular = lightColor
                    * lightIntensity
                    * specularFactor
                    * specularStrength
                    * specularMask;
    
    return float4(ambient + diffuse + specular, 1.0f);
    //return float4(-lightDirection, 1.0f);
}
