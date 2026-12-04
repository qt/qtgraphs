vec4 color;
VARYING vec2 UV;

void MAIN()
{
    if (abs(VAR_WORLD_POSITION.y) > graphHeight)
        discard;

    if (texture(height, UV).a != 1.0)
        discard;

    color = gridColor;
}

void POST_PROCESS()
{
    COLOR_SUM = color;
}


