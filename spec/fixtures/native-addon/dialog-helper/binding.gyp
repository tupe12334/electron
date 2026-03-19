{
  'target_defaults': {
    'conditions': [
      ['OS=="win"', {
        'msvs_disabled_warnings': [
          4530,
          4506,
        ],
      }],
    ],
  },
  'targets': [
    {
      'target_name': 'dialog_helper',
      'sources': [
        'src/main.cc',
      ],
      'conditions': [
        ['OS=="mac"', {
          'sources': [
            'src/dialog_helper_mac.mm',
          ],
          'libraries': [
            '$(SDKROOT)/System/Library/Frameworks/AppKit.framework',
          ],
          'xcode_settings': {
            'OTHER_CFLAGS': ['-fobjc-arc'],
          },
        }],
        ['OS!="mac"', {
          'sources': [
            'src/dialog_helper_stub.cc',
          ],
        }],
      ],
    }
  ]
}
