// PaintBrush.hlsl - realtime diffuse painting
cbuffer cbBrush : register(b0)
{
    float2 gBrushPosUV;
    float gBrushRadius;
    float gBrushStrength; // opacity per frame
    float4 gBrushColor;
    int gBrushActive;
    int gBrushMode; // 0 = paint, 1 = erase
    float2 gPad;
};

RWTexture2D<float4> gPaintMap : register(u0);

[numthreads(8, 8, 1)]
void CS(uint3 id : SV_DispatchThreadID)
{
    if (gBrushActive == 0)
        return;

    uint w, h;
    gPaintMap.GetDimensions(w, h);
    if (id.x >= w || id.y >= h)
        return;

    float2 uv = float2(id.xy) / float2(w, h);
    float dist = length(uv - gBrushPosUV);
    if (dist > gBrushRadius)
        return;

    float falloff = 1.0 - (dist / gBrushRadius);
    falloff = falloff * falloff; // quadratic soft edge

    float4 current = gPaintMap[id.xy];
    float alpha = gBrushStrength * falloff;

    if (gBrushMode == 1) // Erase
    {
        current.a = max(0.0, current.a - alpha * 1.5);
    }
    else // Paint
    {
        current.rgb = lerp(current.rgb, gBrushColor.rgb, alpha);
        current.a = saturate(current.a + alpha * 0.9);
    }

    gPaintMap[id.xy] = current;
}