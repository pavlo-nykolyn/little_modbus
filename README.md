# a little MODBUS RTU implementation

this implementation is devoid of any link with the underlying physical layer. I wanted to write
an implementation that can be used with different physical layers.

The main entity, that the caller needs to define, is mb_Master. It provides the following records:

| record | description |
| --- | --- |
| mb\_frm | the buffer that will contain an RTU frame (given that the communication takes place over a serial link, I directly defined a MODBUS RTU buffer without an additional application layer buffer) |
| mb\_slvAddr | slave address |
| mb\_fc | function code |
| mb\_frm\_sz | current size of the RTU frame |
| mb\_frm\_pLoad\_idx | starting index of the payload contained within the frame |
| mb\_cd\_exc | code that represents a MODBUS exception |

whenever the caller creates an instance of this entity, two records are to be provided: the slave address
and the function code. The same entity can be reused for different transmission purposes (for example,
one transaction can be used to read coil values while the next one can be used to retrieve the value of a
holding register);

currently, two functions are available:

- mb\_PrepFrm\_r , prepares an RTU frame for transmssion. The function code has to belong to the set
  {1, 2, 3, 4} (this function is intended for generating a request frame addressed to one of the four
  entities defined by the MODBUS data model). If the mb\_frm is not empty, it will be reset, together
  with mb\_frm\_sz, before the creation of the new frame;
- mb\_ParseFrm\_r , parses a received frame and "extracts" its payload. The parser performs different
  checks: (i) the answering slave shall be the one addressed by the request, (ii) the computed CRC-16
  sequence shall be the same as the received one, (iii) no exception has been triggered by the answering
  entity. If these checks succeeds, mb\_frm\_pLoad\_idx will be set to the first index of the payload
  component belonging to the MODBUS APDU;

if an exception occurs and gets encoded within the response, its code will be extracted and saved into
the mb\_cd\_exc record.

The modbus_test.c collects some test code for the MODBUS implementation. Moreover, I have created a helper
module for the purpose of dealing with byte sequences. For the sake of simplicity, no standard library
is included in the modules (stdio is an exception but, I use it only for the test code)

if you wish to compile the test code, it is sufficient to invoke:

> make

within the project directory;

> make clean

can be used to clean up the compilation result;
