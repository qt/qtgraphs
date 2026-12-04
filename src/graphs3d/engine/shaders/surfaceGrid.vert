VARYING vec2 UV;

void MAIN()
{
    UV = UV0 * (vertices / range);
    VERTEX = texture(height, UV).rgb;
    POSITION = MODELVIEWPROJECTION_MATRIX * vec4(VERTEX, 1.0);
}
