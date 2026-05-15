# Contact Editor (Variant 8)

Qt Widgets application: address book with multiple contact types, class hierarchy, factory, and polymorphic processing.

## Implemented Requirements

- Abstract base class `Contact` with pure virtual methods:
  - `getName()`, `getContactInfo()`, `getIcon()`, `createDetailWidget()`, `serialize()`, `typeName()`
- Virtual destructor in `Contact`.
- Four derived classes (`final`, methods use `override`):
  - `PersonContact`
  - `CompanyContact`
  - `GroupContact`
  - `EmergencyContact`
- Factory pattern:
  - `ContactFactory::createEmpty(typeName)`
  - `ContactFactory::createFromJson(jsonObject)`
- Polymorphic processing:
  - contacts are stored as `std::vector<std::unique_ptr<Contact>>`
  - all display/save/filter operations process contacts in shared loops through base-class pointers.
- Qt GUI with signals/slots:
  - add/delete contacts by type
  - list display with icons
  - detailed view and editing
  - search/filter
  - JSON load/save

## Class Diagram (Text)

```text
                    +----------------------+
                    |   Contact (abstract) |
                    +----------------------+
                    | +virtual ~Contact()  |
                    | +getName()           |
                    | +getContactInfo()    |
                    | +getIcon()           |
                    | +createDetailWidget()|
                    | +serialize()         |
                    | +typeName()          |
                    +----------^-----------+
                               |
      +-------------+----------+------------+----------------+
      |             |                       |                |
+-------------+ +--------------+ +----------------+ +------------------+
|PersonContact| |CompanyContact| | GroupContact   | |EmergencyContact  |
+-------------+ +--------------+ +----------------+ +------------------+

+--------------------------+
|      ContactFactory      |
+--------------------------+
| +createEmpty(typeName)   |
| +createFromJson(object)  |
| +supportedTypes()        |
+--------------------------+
```

## Hierarchy and Polymorphism

- `MainWindow` never depends on concrete contact classes during runtime operations (display/filter/save).
- It works with `Contact` pointers, calling virtual methods through base-class interface.
- Contact creation is delegated to `ContactFactory`, which chooses derived classes from type code/string in UI or JSON.

## JSON Format Example

```json
{
  "contacts": [
    {
      "type": "Person",
      "name": "Alice",
      "phone": "+1 555 1000",
      "email": "alice@example.com"
    },
    {
      "type": "Company",
      "companyName": "Acme Inc.",
      "phone": "+1 555 2000",
      "website": "acme.example",
      "address": "Main St 1"
    },
    {
      "type": "Group",
      "groupName": "Study Team",
      "description": "University project",
      "members": ["Alice", "Bob", "Carol"]
    },
    {
      "type": "Emergency",
      "name": "Dr. Reed",
      "relation": "Family doctor",
      "phone": "+1 555 9999",
      "priority": 1
    }
  ]
}
```

## Build and Run

```bash
cmake -S . -B build
cmake --build build
./build/address_book
```

On Windows with single-config generators, run the produced `.exe` from build output.
