 














#ifndef VBS_COMPILER_H
#define VBS_COMPILER_H

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

 
#define AST_MAX_STMTS  256
#define AST_MAX_PARAMS 16
#define AST_MAX_ARGS   16

 
typedef enum {
    TOK_EOF = 0,
    TOK_UNKNOWN,

     
    TOK_VOID,
    TOK_INT,
    TOK_FLOAT,
    TOK_DOUBLE,
    TOK_CHAR,
    TOK_SIZE_T,
    TOK_CONST,
    TOK_STATIC,

     
    TOK_IF,
    TOK_ELSE,
    TOK_FOR,
    TOK_WHILE,
    TOK_RETURN,

     
    TOK_IDENT,
    TOK_INT_LIT,
    TOK_FLOAT_LIT,
    TOK_STRING_LIT,

     
    TOK_LPAREN,    
    TOK_RPAREN,    
    TOK_LBRACE,    
    TOK_RBRACE,    
    TOK_LBRACKET,  
    TOK_RBRACKET,  
    TOK_COMMA,     
    TOK_SEMI,      
    TOK_DOT,       
    TOK_ARROW,     

     
    TOK_PLUS,     
    TOK_MINUS,    
    TOK_STAR,     
    TOK_SLASH,    
    TOK_PERCENT,  

     
    TOK_EQ,        
    TOK_PLUS_EQ,   
    TOK_MINUS_EQ,  
    TOK_STAR_EQ,   
    TOK_SLASH_EQ,  

     
    TOK_PLUS_PLUS,    
    TOK_MINUS_MINUS,  

     
    TOK_EQ_EQ,    
    TOK_BANG_EQ,  
    TOK_LT,       
    TOK_GT,       
    TOK_LT_EQ,    
    TOK_GT_EQ,    

     
    TOK_AMP_AMP,    
    TOK_PIPE_PIPE,  
    TOK_BANG,       

     
    TOK_AMP,    
    TOK_PIPE,   
    TOK_CARET,  
    TOK_TILDE,  
    TOK_SHL,    
    TOK_SHR,    
} vbs_tok_kind_t;

 

typedef struct {
    vbs_tok_kind_t kind;
    const char    *start;
    size_t         len;
    int            line;
    int            col;
} vbs_token_t;

 
typedef struct vbs_lexer vbs_lexer_t;

vbs_lexer_t *vbs_lexer_create(const char *src, size_t len);
void         vbs_lexer_destroy(vbs_lexer_t *l);
vbs_token_t  vbs_lexer_next(vbs_lexer_t *l);
vbs_token_t  vbs_lexer_peek(vbs_lexer_t *l);

 
typedef enum {
    AST_TY_VOID = 0,
    AST_TY_INT,
    AST_TY_FLOAT,
    AST_TY_DOUBLE,
    AST_TY_CHAR,
    AST_TY_SIZE_T,
} ast_type_kind_t;

typedef struct {
    ast_type_kind_t kind;
    int             ptr_depth;  
    int             is_const;
} ast_type_t;

 
typedef enum {
    AST_INT_LIT = 0,
    AST_FLOAT_LIT,
    AST_VAR_REF,
    AST_SUBSCRIPT,  
    AST_BINOP,
    AST_UNARY,
    AST_ASSIGN,
    AST_CALL,
    AST_DECL,
    AST_RETURN,
    AST_BLOCK,
    AST_IF,
    AST_FOR,
    AST_WHILE,
    AST_EXPR_STMT,
} ast_node_kind_t;

 
typedef struct ast_node ast_node_t;

struct ast_node {
    ast_node_kind_t kind;
    ast_type_t      resolved_type;

    union {
        long long int_val;    
        float     float_val;  

        struct { char *name; } var;  

         


        struct {
            int         op;
            ast_node_t *lhs;
            ast_node_t *rhs;
        } binop;

        struct {  
            int         op;
            ast_node_t *operand;
        } unary;

        struct {  
            char       *name;
            int         argc;
            ast_node_t *args[AST_MAX_ARGS];
        } call;

        struct {  
            ast_type_t  type;
            char       *name;
            ast_node_t *init;  
        } decl;

        struct {  
            ast_node_t *value;  
        } ret;

        struct {  
            int         n;
            ast_node_t *stmts[AST_MAX_STMTS];
        } block;

        struct {  
            ast_node_t *cond;
            ast_node_t *then_body;
            ast_node_t *else_body;  
        } if_s;

        struct {  
            ast_node_t *init;  
            ast_node_t *cond;  
            ast_node_t *post;  
            ast_node_t *body;
        } for_s;

        struct {  
            ast_node_t *cond;
            ast_node_t *body;
        } while_s;

        struct {  
            ast_node_t *e;
        } expr_stmt;
    } u;
};

 
typedef struct {
    char       *name;
    ast_type_t  return_type;
    int         param_count;
    struct {
        ast_type_t type;
        char      *name;
    } params[AST_MAX_PARAMS];
    ast_node_t *body;
} ast_function_t;

void ast_function_free(ast_function_t *fn);

 
typedef struct vbs_parser vbs_parser_t;

vbs_parser_t   *vbs_parser_create(vbs_lexer_t *l);
void            vbs_parser_destroy(vbs_parser_t *p);
ast_function_t *vbs_parse_function(vbs_parser_t *p);

 

int vbs_typecheck(ast_function_t *fn, char *err_out, size_t err_sz);

 

 

int vbs_compile(const char *src, size_t src_len,
                void **out_fn, size_t *out_size,
                char *err_out, size_t err_sz);

 
int vbs_compile_to_ptx(const char *src, size_t src_len,
                       char *ptx_out, size_t ptx_sz,
                       char *err_out, size_t err_sz);

int vbs_compile_to_msl(const char *src, size_t src_len,
                       char *msl_out, size_t msl_sz,
                       char *err_out, size_t err_sz);

int vbs_compile_to_kernel(const char *src, size_t src_len,
                          uint32_t *kernel_out, size_t *out_words,
                          char *err_out, size_t err_sz);

int vbs_compile_to_gcn(const char *src, size_t src_len,
                       uint32_t *gcn_out, size_t *out_words,
                       char *err_out, size_t err_sz);

 
int ptx_validate(const char *ptx, size_t len,
                 char *err, size_t err_sz);

int vbs_kernel_validate(const uint32_t *words, size_t word_count,
                        char *err, size_t err_sz);

int gcn_validate(const uint32_t *words, size_t word_count,
                 char *err, size_t err_sz);

#ifdef __cplusplus
}
#endif

#endif  
