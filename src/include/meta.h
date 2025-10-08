#ifndef META_H
#define META_H

#include "db_types.h"
#include "input.h"
#include "table.h"

MetaCommandResult do_meta_command(InputBuffer* input_buffer, Table* table);

#endif // META_H


