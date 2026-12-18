# spiel - flexible ECS using annotations in C++26
> As of 18.12.2026, this library has only been tested on GCC16+ since it is the only compiler that currently supports reflection.

spiel is a simple and powerful library for statically composing and querying large amounts of data quickly. By defining simple layouts with the help of easy-to-read annotations, one can rapidly create column-major arrays which are easy to add-to, iterate upon, remove from, and manage. The look and feel was intentionally kept as close as possible to the STL to provide a familiar pattern for newer users.

### Motivation
Ever since reflection for C++ was first conceived, a lot of talk has been about the simplicity of generating structs of arrays (or SoAs) from simple layout structs. [Barry Revzin has a great example](https://brevzin.github.io/c++/2025/05/02/soa/) of that in action. While automatically making simple SoAs from layouts is a huge QoL improvement, there were still things to be improved:
- Ability to compose layouts: How does one properly reuse smaller layouts to construct new ones instead of having to write out every column again?
- Iteration simplicity: What if one has multiple SoAs with similar arrays and wants to iterate on them? Do they have to make sure the arrays have the exact same type and identifier? What about name clashes or memory optimisations?
- Conditional processing: What if one has a bunch of these SoAs and wants to process only some of them? Can there be an automatic system which handles that and processes only the appropriate SoAs?

These questions have brought me to the current iteration of spiel. Here is some minimal example code to show how simple it can be to use (more can be seen in the "examples" directory):

```
DEFINE_LABEL(round);
DERIVE_PROPERTY(measurement, PROP_ROOT(int32_t));

struct [[=spl::pluralise]] physics_data
{
    physics_data(float b) : mass(b), bounce(b) {}

    [[=spl::rename("masses")]]
    float mass;
    float bounce;
};

struct [[=round()]] circle
{
    circle(float b) : radius(5), physics(b) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("radii")]]
    [[=measurement()]]
    int16_t radius;
};

struct [[=spl::pluralise()]] rect
{
    rect(float b) : length(10), width(20), physics(b) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=measurement()]]
    int32_t length;
    [[=measurement()]]
    int16_t width;
};

...

spl::table<rect> rects(100zu);
rects.push_back(rect())
spl::table<circle> circles{75zu, circle(10.f)};
circles.append(20zu);
```

### Overview
Here I will go into each feature into a bit more detail.

#### Tables


> No AI, LLM, or robot was used to plan, teach, or generate any of the code in this repo.

Used to be here: https://github.com/VictorDadaciu/vql
