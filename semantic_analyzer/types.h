#ifndef MAY_TYPES_H
#define MAY_TYPES_H

/**
 * Source location (1-based line and column) attached to tokens, AST nodes,
 * symbols, and diagnostics.
 */
typedef struct SourcePos {
    int line;
    int column;
} SourcePos;

/**
 * Primitive and composite type kinds supported by the MAY language.
 */
typedef enum TypeKind {
    TYPE_VOID,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_STRING,
    TYPE_NULL,
    TYPE_ARRAY,
    TYPE_STRUCT,
    TYPE_ERROR
} TypeKind;

typedef struct StructField StructField;

/**
 * Rich type descriptor supporting primitives, C-style arrays, and structs.
 */
typedef struct Type {
    TypeKind kind;
    struct Type *elem_type;     /* For TYPE_ARRAY: element type */
    int array_len;              /* For TYPE_ARRAY: -1 if unsized/unknown */
    char *struct_name;          /* For TYPE_STRUCT: struct identifier */
    StructField *fields;        /* For TYPE_STRUCT: linked list of fields */
    struct Type *next_alloc;    /* Internal arena list for cleanup */
} Type;

struct StructField {
    char *name;
    Type *type;
    int offset;                 /* Byte offset within struct (4-byte aligned) */
    struct StructField *next;
};

#endif /* MAY_TYPES_H */
