# spiel - flexible ECS using annotations in C++26
> As of 18.12.2026, this library has only been tested on GCC16+ since it is the only compiler that currently supports reflection.

spiel is a simple and powerful library for statically composing and querying large amounts of data quickly. By defining simple layouts with the help of easy-to-read annotations, one can rapidly create column-major arrays which are easy to add-to, iterate upon, remove from, and manage. The look and feel was intentionally kept as close as possible to the STL to provide a familiar pattern for newer users.

### 🦺 How to use
spiel is a platform-independent library with no dependencies. It requires a C++26 compiler and officially supports the following compilers:
- GCC16 and higher.

spiel is a header-only library, so there is nothing to build. You can just include the headers as-needed. Nevertheless, there is CMake support which defines an interface library project `spiel`:
```
find_package(spiel)
target_link_libraries(<your-project> spiel::spiel)
```

### 📻 Motivation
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
    int32_t width;
};

...

spl::table<rect> rects(100zu);
rects.push_back(rect());
for (float& mass : rects.views.masses)
    mass = 42.f;
for (int32_t& width : rects.views.widths)
    width = 67;

...

spl::table<circle> circles{75zu, circle(10.f)};
circles.append(20zu);
for (int16_t& radius : circles.view<measurement>()) // same as circles.views.radii, in this case.
    width = 67;

...

SYSTEM [[=needs<round>]]
print_area_of_circles
{
    void PROCESS(spl::Table auto& table)
    {
        for (const float& radius : table.views.radii)
            std::println("Area: {}", radius * radius * pi);
    }
};

struct shapes_group
{
    spl::table<circle> red_circles;
    spl::table<circle> blue_circles;
    spl::table<circle> green_circles;
    spl::table<square> squares;
};

spl::table_group<shapes_group> shapes;
shapes.apply<print_area_of_circles>(); // will print for red_circles, blue_circles, and green_circles, but not squares because they are not round
```

<details>
<summary> 📒 Overview </summary>
Here I will go into each feature into a bit more detail.

#### Tables
Tables are the bread-and-butter of spiel. They are the main concept and most other concepts and structures depend on them. The most basic way to understand tables is as SoAs described by the public member variables of some layout. For example, one of the simplest tables can be declared as such:
```
struct [[=spl::pluralise]] person
{
    std::string name;
    size_t id;
};

spl::table<person> people(30zu); // NOTE: reserves space for 30 elements, does not initialize 30 elements like std::vector
size_t count = people.count(); // 0zu
size_t capacity = people.capacity(); // 30zu
spl::Table<person> people2(30zu, person{}); // this actually default-constructs 30 elements
count = people2.count(); // 30zu
capacity = people2.capacity(); // 30zu
```

The table above will be generated like so:
```
      | 0      | 1      | 2      | ...
names | string | string | string | ...
ids   | size_t | size_t | size_t | ...
```
Notice that these column names have had the letter s added to them. That is because we declared our layout with the `spl::pluralise` annotation. We will see that most things in spiel are achieved by composing annotations on member variables or entire types.

We must think of these columns (which are accessed by writing `people.views`) as views into vectors of their declared types: they can be iterated, indexed, queried for counts and capacities, but their structures _cannot_ be modified. Only through the table can one add or remove elements. The reasoning for that is obvious, all the elements at some index i together represent a person. All elements of a row must, thus, move together.

Iteration of columns is therefore simple and cache-efficient:
```
for (const std::string& name : people.views.names)
    std::println("Name: ", name);
for (auto it = people.views.ids.rbegin(); it != people.views.ids.rend(); ++it)
    *it += 5;
```

One can append elements to end of the columns similarly to how `std::vectors` do it:
```
people.push_back(); // default initializes
person p{ "Barfolomew", 23 };
people.push_back(std::move(p)); // move initializes
people.append(10zu, person{ "Lone Starr", 91 }); // copy initializes 10 elements
```

Rows can be sorted based on passed functors:
```
people.sort([](auto& people, size_t left, size_t right){
    return people.views.ids[left] < people.views.ids[right];
});
```

Rows can be removed by index or based on predicates
```
people.remove(25zu);
people.unordered_remove_if([](auto& people, size_t i){
    return people.views.names.size() > 8;
});
```

> NOTE: Just like with `std::vectors`, adding and removing elements invalidates iterators.

#### Composition of Tables
Let's say we want to create a new layout based on `person`. Naively, we would have the following 2 options:
```
// Option 1:
struct [[=spl::pluralise]] mage
{
    person person_data;
    float mana;
};

// Option 2:
struct [[=spl::pluralise]] mage
{
    std::string name;
    size_t id;
    float mana;
};
```

Both of these solutions have potential problems. The first example creates a view of type `person` instead of one of type `std::string` and one of type `size_t` like before. The second option creates the 2 views, but at the cost of manually copying the exact same structure from `person`. In the future the structure of `person` might change which would cause the `mage` declaration to go out-of-sync unless manually updated. Spiel offers a third option:
```
// Option 3:
struct [[=spl::pluralise]] mage
{
    [[=spl::flatten]] person p;
    float mana;
};
```

Now, we get the ease-of-use of option 1 with the same underlying structure in option 2. Only table-like layouts can be flattened in this way, otherwise your notation gets ignored. Table-like layouts are those which have at least 1 public member variable:
```
class privates // won't flatten
{
    int x;
};

struct empty{}; // won't flatten

struct almost_empty // will flatten, but will only create a view for e.
{
    empty e;
private:
    int x;
};
```

Flattening is recursive so watch out for name clashes:
```
struct archmage
{
    [[=spl::flatten]]
    mage m;

    int students;
};

         | 0      | 1      | 2      | ...
names    | string | string | string | ...
ids      | size_t | size_t | size_t | ...
manas    | float  | float  | float  | ...
students | int    | int    | int    | ...
```

> NOTE: spl::pluralise does not alter nested/flattened view names, only view names which are immediately visible in the layout. This allows library developers to control how their layouts will always look no matter who uses them.

#### Properties
We wrap basic data types into classes or use aliases to tell the reader that our data isn't just some loose bytes, but have are modeling some specific higer-level concepts. Users should be able to describe the data in this way without having to create a class for every new concept, without having to worry about exact naming or typing, and to be able to decide what to do with data that does or does not have implement one of these high-level concepts.

For this, we can declare properties and make views for them:
```
namespace props
{
DERIVE_PROPERTY(damage, PROP_ROOT(int64_t));
    DERIVE_PROPERTY(magic_damage,    damage);
    DERIVE_PROPERTY(physical_damage, damage);

DERIVE_PROPERTY(name, PROP_ROOT(std::string));
DERIVE_PROPERTY(desc, PROP_ROOT(std::string));
}

struct item_metadata
{
    [[=props::name()]] std::string name;
    [[=props::desc()]] std::string desc;
}

struct [[=spl::pluralise]] spell
{
    [[=props::magic_damage()]]
    int16_t dmg; // int16_t because our damage values will never exceed, let's say, 1000, but it must be convertible to int64_t from the property root declaration

    [[=spl::flatten]]
    item_metadata item_data;
};

struct [[=spl::pluralise]] dagger
{
    [[=props::physical_damage()]]
    int8_t dmg; // daggers might do even less damage than a spell, so why waste the space?

    item_metadata item;
};

spl::table<spell> spells(50zu, spell{});
spl::table<dagger> daggers(50zu, dagger{});

// IMPORTANT!
auto dmg_view = spells.view<props::damage>(); // equivalent to spells.views.dmgs
auto magic_dmg_view = spells.view<props::magic_damage>(); // equivalent to spells.views.dmgs
auto physical_dmg_view = daggers.view<props::physical_damage>(); // equivalent to daggers.views.dmgs

auto spell_descs = spells.view<props::desc>(); // equivalent to spells.views.descs
// IMPORTANT!
auto dagger_descs = spells.view<props::desc>(); // daggers.views.items[5].desc == desc_view[5]
```

> NOTE: Annotations in C++ are actually constexpr values, not types. Don't forget the () when creating property and label annotations.

First of all, it is important to note that `view<P>()` will return the first view which is exactly the same or is a _descendent_ of `P`. That is why the first query compiles successfully and returns the same thing as a query for `magic_damage`. If you 2 or more views that can be returned with the same property, you can select which one is returned by passing the index along with the property: `view<P, I>()`.

Second of all, when looking for properties to construct a view, the table peeks inside classes which are considered table-like: `dagger::item` is not flattened, and yet `dagger_descs` created above points to item descriptions just like `spell_descs` does, except it jumps over the names in the `item_metadata` column while iterating or indexing. You must be careful, then, because you might be pointing to something else you forgot you included! To be really sure that you are pointing to the right property, you can derive a new one, similar to `magic_damage` and `physical_damage` above.

The following function compiles and runs without a hitch when called with both tables:

```
void print_item_metadata(spl::Table auto& table)
{
    auto name_view = table.view<props::name>();
    auto desc_view = table.view<props::desc>();
    size_t i = 0zu;
    for (const std::string& name : name_view)
        std::println("Item {}: {}", name, desc_view[i++]);
}
...
print_item_metadata(spells);
print_item_metadata(daggers);
```

If a view is requested for a property which the table does not have, compilation fails.

#### Labels
Labels are similar to properties, but describe no underlying physical data and are applied to tables, not to members. Labels will become useful later, but we can go over the basic usage here.
```
DEFINE_LABEL(big);
DERIVE_LABEL(huge, big);

struct [[=big()]] bear
{
    ...
};

struct [[=huge()]] blue_whale
{
    ...
};
```

One thing to note is that tables inherit nested flattened labels. For example:
```
DEFINE_LABEL(can_kick);
DEFINE_LABEL(can_punch);

struct [[=can_kick()]] foot
{
    ...
};

struct [[=can_punch()]] hand
{
    [[=spl::flatten]] foot;
    ...
};
```
All tables with layout `hand` now can both kick and punch, which isn't right. To avoid this, we can annotate `hand` with `spl::ignore_nested_labels`.

#### Systems
A system is an annotated functor object which processes the elements of a table. For example, we could have the following system:

```
DEFINE_LABEL(outlined);
DERIVE_PROPERTY(damage, PROP_ROOT(float));
DERIVE_PROPERTY(hands, PROP_ROOT(hand));

SYSTEM [[=needs<damage>, =rejects<outlined>, =needs<hands, 2>]]
punching_system
{    
    void PROCESS(spl::Table auto& table, float multiplier)
    {
        ...
    }
};
```

This is saying the following things:
- This system needs the damage property;
- Will not accept tables with the outlined label;
- Needs at least 2 hand properties;
- Accepts a float parameter.

We can then apply this system onto a table in the following equivalent ways:
```
table.apply<punching_system>(5.f);
table.apply(punching_system{}, 5.0f);
spl::apply<punching_system>(table, 5.f);
spl::apply(punching_system{}, table, 5.f);
```

If the table does _not_ match the restrictions annotated by the system, then compilation fails.

#### Table groups
As the name suggests, the table group acts mainly as storage for a group of tables. The simplest usage would be:
```
DEFINE_LABEL(armored);
DEFINE_LABEL(transformed);

struct goblin { ... };
struct orc { ... };
struct werewolf { ... };

struct monster_group
{
    spl::table<goblin> goblins;

    [[=armored()]]
    spl::table<goblin> armored_goblins;

    spl::table<orc> orcs;

    [[=transformed()]]
    spl::table<werewolf> transformed_wolves;

    spl::table<werewolf> human_wolves;
};

spl::table_group<monster_group> monsters;
...
size_t orcs_count = monsters.tables.orcs.count();
size_t transformed_count = monsters.tables.transformed_wolves.count();
```

There is a layout object, similar to tables, but here the public members must be tables (TODO: or references/pointers in the future?). We can add extra labels to our member tables, as well. These tables can be used normally, exactly like before.

Systems can also be applied onto table groups and will attempt to process each table in sequence as if they had been called manually. The key difference is that the table group merely skips tables which do not match the system. The effect of this is that no matter what changes occur in the definitions of the underlying tables or systems, every table group will only run what is necessary and nothing more.

Let's say goblins and orcs both have a weapons property, we could say:
```
SYSTEM [[=needs<weapon>]]
damage_with_weapon
{
    void PROCESS(spl::Table auto& table)
    {
        auto weapon_view = spl::view<weapon>(table);
        ...
    }
};
...
monsters.apply<damage_with_weapon>();
```

Now, the first 3 tables in `monsters_group` are processed by the system, but the rest are ignored. Now let's say:
```
SYSTEM [[=needs<weapon>, =rejects<armored>]]
damage_with_weapon
{
    void PROCESS(spl::Table auto& table)
    {
        auto weapon_view = spl::view<weapon>(table);
        ...
    }
};
...
monsters.apply<damage_with_weapon>();
```

Now, the first `armored_goblins` table is also ignored!
</details>

---

I think this framework, with the right users, has the potential to be very powerful. I haven't done any real testing on compilation speeds, but I think reflection should not have as much overhead as normal templated code. I suspect that this framework can create fast run times and quick iterations.

> No AI, LLM, or robot was used to plan, teach, or generate any of the code in this repo. Used to be here: https://github.com/VictorDadaciu/vql
