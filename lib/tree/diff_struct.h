#ifndef DIFF_STRUCT_H_INCLUDED
#define DIFF_STRUCT_H_INCLUDED

#define GET_NODE_NUM_VALUE(node) node->value.num_type_value

#define GET_OPERATION_FUNC_PTR(node) node->value.op_type_value.operation_func_ptr
#define GET_OPERATION_TYPE(node) node->value.op_type_value.operation_type
#define GET_OPERATION_ARGUMENTS_COUNT(node) node->value.op_type_value.arguments_count
#define GET_OPERATION_VALUE(node) node->value.op_type_value
#define GET_OPERATION_TEX_NAME(node) node->value.op_type_value.latex_operation_name
#define GET_OPERATION_NAME(node) node->value.op_type_value.operation_name

#define GET_VARIABLE_NAME(node) node->value.variable_type_value->variable_name
#define GET_VARIABLE_VALUE(node) node->value.variable_type_value->variable_value
#define GET_VARIABLE_HASH(node) node->value.variable_type_value->variable_hash

struct Variable_t {
    const char *variable_name;
    unsigned int variable_num;
    int variable_hash;
    double variable_value;
};

enum NodeTypes {
    OperationType,
    VariableType,
    NumberType
};

struct DiffType_t {
    NodeTypes type_num;
    const char *type_name;
};

 const DiffType_t NodeTypes_ARRAY[] = { 
    {OperationType, "OP"},
    {VariableType,  "VAR"},
    {NumberType,    "NUM"}
};

enum Operations {
    AddictionOperation,
    SubstractionOperation,
    MultiplicationOperation,
    DivisionOperation,
    SinOperation,
    CosOperation,
    PowOperation,
    SinHyperbolicOperation,
    CosHyperbolicOperation,
    TanOperation,
    TanHyperbolicOperation,
    ArcSinOperation,
    ArcCosOperation,
    ArcTanOperation
};

enum OperationArgumentsCount {
    Binary,
    Unary
};

struct Operation_t {
    Operations operation_type;
    const char *operation_name;
    int operation_hash;
    double (*operation_func_ptr) (double first_num, double second_num);
    OperationArgumentsCount arguments_count;
    const char* latex_operation_name;
};

union value_t {
    Operation_t op_type_value;
    double num_type_value;
    Variable_t *variable_type_value;
};

struct Node_t {
    NodeTypes   type;
    Node_t *left;
    Node_t *right;
    value_t value;
    Node_t *parent;
};

struct Tree_t {
    Node_t *root;
    int nodes_count;
};

double RunAddictionOperation(double first_num, double second_num);
double RunMultiplicationOperation(double first_num, double second_num);
double RunDIvisionOperation(double first_num, double second_num);
double RunSubstractionOperation(double first_num, double second_num);
double RunSinOperation(double first_num, double second_num);
double RunCosOperation(double first_num, double second_num);
double RunPowOperation(double first_num, double second_num);
double RunSinHyperbolicOperation(double first_num, double second_num);
double RunCosHyperbolicOperation(double first_num, double second_num);
double RunTanOperation(double first_num, double second_num);
double RunTanHyperbolicOperation(double first_num, double second_num);
double RunArcSinOperation(double first_num, double second_num);
double RunArcCosOperation(double first_num, double second_num);
double RunArcTanOperation(double first_num, double second_num);

int CountStringHashDJB2(const char *curr_string);

bool CheckIfOperationsArrayCorrect();

Operation_t const OPERATIONS_ARRAY[] = {
{ AddictionOperation,     "+",      CountStringHashDJB2("+"),   RunAddictionOperation      , Binary , "+"       },
{ SubstractionOperation,  "-",      CountStringHashDJB2("-"),   RunSubstractionOperation   , Binary , "-"       },
{ MultiplicationOperation,"*",      CountStringHashDJB2("*"),   RunMultiplicationOperation , Binary , "\\cdot"  },
{ DivisionOperation,      "/",      CountStringHashDJB2("/"),   RunDIvisionOperation       , Binary , "\\frac"  }, 
{ SinOperation,           "sin",    CountStringHashDJB2("sin"), RunSinOperation            , Unary  , "\\sin"   },
{ CosOperation,           "cos",    CountStringHashDJB2("cos"), RunCosOperation            , Unary  , "\\cos"   },
{ PowOperation,           "pow",    CountStringHashDJB2("pow"), RunPowOperation            , Binary , "^"       },
{ SinHyperbolicOperation, "sh",     CountStringHashDJB2("sh"),  RunSinHyperbolicOperation  , Unary  , "\\sinh"  },
{ CosHyperbolicOperation, "ch",     CountStringHashDJB2("ch"),  RunCosHyperbolicOperation  , Unary  , "\\cosh"  }, 
{ TanOperation,           "tg",     CountStringHashDJB2("tg"),  RunTanOperation            , Unary  , "\\tan"   },
{ TanHyperbolicOperation, "th",     CountStringHashDJB2("th"),  RunTanHyperbolicOperation  , Unary  , "\\tanh"  },
{ ArcSinOperation,        "asin",   CountStringHashDJB2("asin"),RunArcSinOperation         , Unary  , "\\arcsin"},
{ ArcCosOperation,        "acos",   CountStringHashDJB2("acos"),RunArcCosOperation         , Unary  , "\\arccos"}, 
{ ArcTanOperation,        "atg",    CountStringHashDJB2("atg"), RunArcTanOperation         , Unary  , "\\arctg" } };

const int OPERATIONS_COUNT = sizeof(OPERATIONS_ARRAY) / sizeof(Operation_t);

//const bool OperationsArrayCheckingResult = CheckIfOperationsArrayCorrect();

extern Variable_t *variables_array;
extern unsigned int variables_count;

Node_t *CreateNewNode(NodeTypes type, Node_t *left, Node_t *right, value_t value);
Node_t *CopyNode(Node_t *node);

Node_t *CreateNewNumNode(NodeTypes type, Node_t *left, Node_t *right, double value);
Node_t *CreateNewOperationNode(NodeTypes type, Node_t *left, Node_t *right, Operation_t value);
Node_t *CreateNewVariableNode(NodeTypes type, Node_t *left, Node_t *right, Variable_t *value);

Node_t *SimplifyDiffTree(Node_t *node);

Node_t *CountConstants(Node_t *curr_node, bool *IsTreeChanged);

Node_t *DeleteUselessElements(Node_t *curr_node, bool *IsTreeChanged);
Node_t *TryToOptimizeNode(Node_t *curr_node, bool *IsTreeChanged);

Node_t *DeleteOneNeutralElement(Node_t *parent_node, Node_t *first_Neutral_elem_node, Node_t *second_node, bool *IsTreeChanged);
Node_t *DeleteBothNeutralElementsAndChangeValueToZero(Node_t *curr_node, bool *IsTreeChanged);

void DeleteNode(Node_t *node);

double CountNodeValue(Node_t* node);

void FillVariableValue(const char *variable_name, double variable_value);

Node_t *SetNodeParent(Node_t *node, Node_t *parent);

#endif // DIFF_STRUCT_H_INCLUDED
